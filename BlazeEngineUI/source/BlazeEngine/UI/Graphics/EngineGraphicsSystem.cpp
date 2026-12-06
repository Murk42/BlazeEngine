#include "pch.h"
#include "BlazeEngine/UI/Graphics/EngineGraphicsSystem.h"

#include "BlazeEngine/Core/Common/BufferStream.h"
#include "BlazeEngine/External/rectpack2D/rectpack2D.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLShader.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2D.h"
#include "BlazeEngine/UI/Graphics/Shaders/Shaders.h"

namespace Blaze::UI
{
	static constexpr uintMem GroupTextureCount = 8;
	struct Engine::GraphicsSystem::RenderInstance
	{
		Vec4u8 fillColor;
		Vec4u8 borderColor;
		Vec2i16 pos;
		Vec2u16 size;
		Vec2u16 uv1;
		Vec2u16 uv2;
		uint16 rotation;
		uint8 cornerRadius;
		uint8 colorBlendFactor;
		uint8 alphaBlendFactor;
		uint8 borderThickness;
		uint8 depth;
		uint8 textureIndex;
		Vec2i16 clipMin; //Relative to pos, in the primitive's rotated frame
		Vec2i16 clipMax; //Relative to pos, in the primitive's rotated frame
	};

	struct Engine::GraphicsSystem::GroupData
	{
		const Graphics::OpenGL::Texture2D_OpenGL* textures[GroupTextureCount] { };
		uintMem textureCount = 0;
		uintMem renderInstanceCount = 0;
	};

	Engine::GraphicsSystem::GraphicsSystem(Graphics::OpenGL::GraphicsContext_OpenGL& graphicsContext)
		: graphicsContext(graphicsContext), renderInstanceMap(nullptr), renderInstanceCount(0),
		rebuildRenderData(true)
	{
		LoadShaders();
		SetupVertexArrayFormat();
	}
	Engine::GraphicsSystem::~GraphicsSystem() = default;
	void Engine::GraphicsSystem::Clean(Screen& screen)
	{
	}
	void Engine::GraphicsSystem::Render(const Graphics::RenderContext& renderContext)
	{
		BuildRenderData();

		Vec2u targetSize = renderContext.GetFramebuffer().GetSize();
		Mat4f projectionMatrix = Mat4f::OrthographicProjection(0, targetSize.x, 0, targetSize.y, 0.0f, 1.0f);

		genericShaderProgram.SetUniform(0, projectionMatrix);

		for (uintMem i = 0; i < GroupTextureCount; ++i)
			genericShaderProgram.SetUniform(1 + i, static_cast<int>(i));

		graphicsContext.SelectProgram(&genericShaderProgram);
		graphicsContext.SelectVertexArray(&vertexArray);

		uintMem instanceOffset = 0;
		for (auto& group : groups)
		{
			for (uintMem i = 0; i < group.textureCount; ++i)
			{
				if (group.textures[i] == nullptr)
					BLAZE_LOG_ERROR("Unbound texture when rendering UI");

				graphicsContext.SetActiveTextureSlot(i);
				graphicsContext.SelectTexture(group.textures[i]);
			}

			graphicsContext.RenderInstancedPrimitiveArray(Graphics::OpenGL::PrimitiveType::TriangleStrip, 0, 4, instanceOffset, group.renderInstanceCount);

			instanceOffset += group.renderInstanceCount;
		}

		renderInstanceBufferFence.SetFence();
	}
	void Engine::GraphicsSystem::ScreenAdded(Screen& screen)
	{
		screens.AddBack(screen);

		for (auto& node : screen.GetTree())
			for (auto& component : node.GetComponents())
				if (auto renderComponent = dynamic_cast<RenderComponent*>(&component))
					ComponentAdded(*renderComponent);
	}
	void Engine::GraphicsSystem::ScreenRemoved(Screen& screen)
	{
		screens.Erase(screen);

		for (auto& node : screen.GetTree())
			for (auto& component : node.GetComponents())
				if (auto renderComponent = dynamic_cast<RenderComponent*>(&component))
					ComponentRemoved(*renderComponent);
	}
	void Engine::GraphicsSystem::NodeCreated(const Screen::NodeCreatedSignal& signal)
	{
		for (auto& component : signal.node.GetComponents())
			if (auto renderComponent = dynamic_cast<RenderComponent*>(&component))
				ComponentAdded(*renderComponent);
	}
	void Engine::GraphicsSystem::NodeDestroyed(const Screen::NodeDestroyedSignal& signal)
	{
		for (auto& component : signal.node.GetComponents())
			if (auto renderComponent = dynamic_cast<RenderComponent*>(&component))
				ComponentRemoved(*renderComponent);
	}
	void Engine::GraphicsSystem::SubtreeEnabledStateChanged(const Screen::SubtreeEnabledStateChangedSignal& signal)
	{
		if (signal.node.IsEnabled())
		{
			for (auto& node : signal.node.GetTree())
				for (auto& component : node.GetComponents())
					if (auto renderComponent = dynamic_cast<RenderComponent*>(&component))
						ComponentAdded(*renderComponent);
		}
		else
		{
			for (auto& node : signal.node.GetTree())
				for (auto& component : node.GetComponents())
					if (auto renderComponent = dynamic_cast<RenderComponent*>(&component))
						ComponentRemoved(*renderComponent);
		}
	}
	void Engine::GraphicsSystem::ComponentAdded(RenderComponent& renderComponent)
	{
		ComponentDirty(renderComponent);
	}
	void Engine::GraphicsSystem::ComponentRemoved(RenderComponent& renderComponent)
	{
		RemoveComponentFromDirtyList(renderComponent);
	}
	void Engine::GraphicsSystem::ComponentDirty(RenderComponent& renderComponent)
	{
		if (!renderComponent.node.IsEnabled())
			return;

		AddComponentToDirtyList(renderComponent);
	}
	void Engine::GraphicsSystem::LoadShaders()
	{
		Graphics::OpenGL::VertexShader vert{ ShaderSources::genericUI_vert };
		Graphics::OpenGL::FragmentShader frag{ ShaderSources::genericUI_frag };
		genericShaderProgram.LinkShaders({ vert, frag });
	}
	void Engine::GraphicsSystem::SetupVertexArrayFormat()
	{
		using namespace Graphics::OpenGL;

		vertexArray.SetVertexAttribute({ 0, &RenderInstance::fillColor, 1, 0, NormalizedVertexAttributeType::Uint8 });
		vertexArray.SetVertexAttribute({ 1, &RenderInstance::borderColor, 1, 0, NormalizedVertexAttributeType::Uint8 });
		vertexArray.SetVertexAttribute({ 2, &RenderInstance::pos, 1 });
		vertexArray.SetVertexAttribute({ 3, &RenderInstance::size, 1 });
		vertexArray.SetVertexAttribute({ 4, &RenderInstance::uv1, 1 });
		vertexArray.SetVertexAttribute({ 5, &RenderInstance::uv2, 1 });
		vertexArray.SetVertexAttribute({ 6, &RenderInstance::rotation, 1, 0, NormalizedVertexAttributeType::Uint16 });
		vertexArray.SetVertexAttribute({ 7, &RenderInstance::cornerRadius, 1 });
		vertexArray.SetVertexAttribute({ 8, &RenderInstance::colorBlendFactor, 1, 0, NormalizedVertexAttributeType::Uint8 });
		vertexArray.SetVertexAttribute({ 9, &RenderInstance::alphaBlendFactor, 1, 0, NormalizedVertexAttributeType::Uint8 });
		vertexArray.SetVertexAttribute({ 10, &RenderInstance::borderThickness, 1 });
		vertexArray.SetVertexAttribute({ 11, &RenderInstance::depth, 1, 0, NormalizedVertexAttributeType::Uint8 });
		vertexArray.SetVertexAttribute({ 12, &RenderInstance::textureIndex , 1 });
		vertexArray.SetVertexAttribute({ 13, &RenderInstance::clipMin, 1 });
		vertexArray.SetVertexAttribute({ 14, &RenderInstance::clipMax, 1 });
	}
	void Engine::GraphicsSystem::SetupVertexArrayBufferBindings()
	{
		vertexArray.SetBindingBuffer(0, &renderInstanceBuffer, sizeof(RenderInstance), 0);
	}
	void Engine::GraphicsSystem::AllocateRenderDataBuffer(uintMem capacity)
	{
		using enum Graphics::OpenGL::GraphicsBufferMapAccessFlags;
		using enum Graphics::OpenGL::GraphicsBufferMapType;
		using enum Graphics::OpenGL::GraphicsBufferMapOptions;

		if (renderInstanceMap != nullptr)
			renderInstanceBuffer.UnmapBuffer();

		renderInstanceBuffer = { };

		renderInstanceBuffer.Allocate(nullptr, sizeof(RenderInstance) * capacity, Write, PersistentCoherent);
		renderInstanceMap = static_cast<RenderInstance*>(renderInstanceBuffer.MapBufferRange(0, sizeof(RenderInstance) * capacity, ExplicitFlush | Unsynchronized));
		renderInstanceCapacity = capacity;

		SetupVertexArrayBufferBindings();
	}
	void Engine::GraphicsSystem::BuildRenderData()
	{
		if (rebuildRenderData)
			RebuildRenderData();
		else
			ProcessDirtyComponents();
	}
	void Engine::GraphicsSystem::RebuildRenderData()
	{
		Array<RenderInstance> renderInstanceArray;

		Node* currentNode = nullptr;
		NodeClipRect currentClipRect;

		auto NewGroup = [&]
			{
				auto& group = *groups.AddBack();
			};

		auto AddToLastGroup = [&](const Graphics::OpenGL::Texture2D_OpenGL* texture) -> uint8
			{
				uint8 index = 0;

				if (texture != nullptr)
				{
					if (groups.Last().textureCount == GroupTextureCount)
					{
						NewGroup();
						index = 0;
					}
					else
						index = groups.Last().textureCount++;

					groups.Last().textures[index] = texture;
				}

				++groups.Last().renderInstanceCount;

				return index;
			};

		auto AddPrimitive = [&](const RenderPrimitive& primitive)
			{
				auto texture = dynamic_cast<const Graphics::OpenGL::Texture2D_OpenGL*>(primitive.texture);

				uint8 textureIndex = AddToLastGroup(texture);
				renderInstanceArray.AddBack(GetRenderData(*currentNode, currentClipRect, primitive, textureIndex));

				++renderInstanceCount;
			};

		struct RenderPrimitiveList : public IRenderPrimitiveList
		{
			decltype(AddPrimitive) func;

			RenderPrimitiveList(decltype(AddPrimitive) func) : func(func) {}

			void Add(const RenderPrimitive& primitive) override
			{
				func(primitive);
			}
			void Add(const ArrayView<RenderPrimitive>& primitives) override
			{
				for (auto& primitive : primitives)
					func(primitive);
			}
		} renderPrimitiveList{ AddPrimitive }; 
		
		renderInstanceCount = 0;

		renderInstanceBufferFence.BlockClient(1.0f);
		groups.Clear();

		NewGroup();

		for (auto& screen : screens)
			for (auto& node : screen.GetTree())
			{
				currentNode = &node;

				if (!node.IsEnabled())
					continue;

				for (auto& component : node.GetComponents())
					if (auto renderComponent = dynamic_cast<RenderComponent*>(&component))
					{
						currentClipRect = node.GetClipRect().Intersect(renderComponent->GetClipRect());
						renderComponent->GetRenderPrimitives(renderPrimitiveList);
					}
			}

		AllocateRenderDataBuffer(renderInstanceArray.Count());
		memcpy(renderInstanceMap, renderInstanceArray.Ptr(), renderInstanceArray.Count() * sizeof(RenderInstance));
		renderInstanceBuffer.FlushBufferRange(0, renderInstanceArray.Count() * sizeof(RenderInstance));

		rebuildRenderData = false;
	}
	void Engine::GraphicsSystem::ProcessDirtyComponents()
	{
	}
	void Engine::GraphicsSystem::RebuildTextureArray()
	{
		
	}
	void Engine::GraphicsSystem::AddComponentToDirtyList(RenderComponent& component)
	{
		rebuildRenderData = true;
	}
	void Engine::GraphicsSystem::RemoveComponentFromDirtyList(RenderComponent& component)
	{

		rebuildRenderData = true;
	}
	auto Engine::GraphicsSystem::GetRenderData(const Node& node, const NodeClipRect& clipRect, const RenderPrimitive& renderPrimitive, uint8 textureIndex) -> RenderInstance
	{
		float rotation = node.GetFinalTransform().rotation;
		float twoPi = static_cast<float>(Math::PI) * 2.0f;

		// Wrap to [-2pi, 2pi]
		rotation = std::fmod(rotation, twoPi);
		// Wrap negative values to positive
		if (rotation < 0.0f)
			rotation += twoPi;

		// Now it is perfectly safe to scale and cast
		uint16 packedRotation = static_cast<uint16>((rotation / twoPi) * UINT16_MAX);

		const NodeFinalTransform& finalTransform = node.GetFinalTransform();
		// The primitive offset is in the node's frame, so it has to be rotated with the node
		const Vec2f rotatedOffset = finalTransform.Right() * renderPrimitive.offset.x + finalTransform.Up() * renderPrimitive.offset.y;
		const Vec2i16 pos = static_cast<Vec2i16>(Math::Round(finalTransform.position + rotatedOffset));

		// The node clip rect is relative to the node's final position. Make it relative to the primitive position, which
		// is offset in screen space (and rounded), by expressing that offset in the node's frame
		const Vec2f screenSpaceDelta = Vec2f(pos) - finalTransform.position;
		const Vec2f delta = { finalTransform.Right().DotProduct(screenSpaceDelta), finalTransform.Up().DotProduct(screenSpaceDelta) };

		auto PackClipValue = [](float value) -> int16 {
			return static_cast<int16>(Math::Clamp(std::round(value), static_cast<float>(INT16_MIN), static_cast<float>(INT16_MAX)));
			};

		return {
			.fillColor = static_cast<ColorRGBA>(renderPrimitive.fillColor),
			.borderColor = static_cast<ColorRGBA>(renderPrimitive.borderColor),
			.pos = pos,
			.size = static_cast<Vec2u16>(Math::Round(renderPrimitive.size)),
			.uv1 = static_cast<Vec2u16>(renderPrimitive.uv1),
			.uv2 = static_cast<Vec2u16>(renderPrimitive.uv2),
			.rotation = packedRotation,
			.cornerRadius = static_cast<uint8>(Math::Clamp(renderPrimitive.cornerRadius, 0.0f, 255.0f)),
			.colorBlendFactor = static_cast<uint8>(Math::Clamp(renderPrimitive.colorBlendFactor * 255, 0.0f, 255.0f)),
			.alphaBlendFactor = static_cast<uint8>(Math::Clamp(renderPrimitive.alphaBlendFactor * 255, 0.0f, 255.0f)),
			.borderThickness = static_cast<uint8>(Math::Clamp(renderPrimitive.borderThickness, 0.0f, 255.0f)),
			.depth = 0,
			.textureIndex = textureIndex,
			.clipMin = { PackClipValue(clipRect.min.x - delta.x), PackClipValue(clipRect.min.y - delta.y) },
			.clipMax = { PackClipValue(clipRect.max.x - delta.x), PackClipValue(clipRect.max.y - delta.y) },
		};
	}
}
