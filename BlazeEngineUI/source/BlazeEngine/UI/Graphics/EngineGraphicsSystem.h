#pragma once
#include "BlazeEngine/Core/Container/Map.h"
#include "BlazeEngine/Graphics/Core/OpenGL/GraphicsContext_OpenGL.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLFence.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLGraphicsBuffer.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLProgram.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/OpenGLVertexArray.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2DArray.h"
#include "BlazeEngine/UI/Core/Engine.h"
#include "BlazeEngine/UI/Graphics/ImageView.h"
#include "BlazeEngine/UI/Graphics/IGraphicsSystem.h"

namespace Blaze::UI
{
	class Engine::GraphicsSystem : public IGraphicsSystem
	{
	public:
		explicit GraphicsSystem(Graphics::OpenGL::GraphicsContext_OpenGL& graphicsContext);
		~GraphicsSystem() override;

		void Clean(Screen& screen);
		void Render(const Graphics::RenderContext& renderContext) override;

		Graphics::OpenGL::GraphicsContext_OpenGL& GetGraphicsContext() const override { return graphicsContext; }
	protected:
		void ComponentAdded(RenderComponent& renderComponent) override;
		void ComponentRemoved(RenderComponent& renderComponent) override;
		void ComponentDirty(RenderComponent& renderComponent) override;
	public:
		struct RenderInstance;
		struct GroupData;

		Graphics::OpenGL::GraphicsContext_OpenGL& graphicsContext;

		Graphics::OpenGL::ShaderProgram genericShaderProgram;
		Graphics::OpenGL::VertexArray vertexArray;
		Graphics::OpenGL::Fence renderInstanceBufferFence;
		Graphics::OpenGL::ImmutableMappedGraphicsBuffer renderInstanceBuffer;
		RenderInstance* renderInstanceMap;
		uintMem renderInstanceCapacity;
		uintMem renderInstanceCount;

		DualList<GroupData> groups;

		Array<Screen&> screens;

		bool rebuildRenderData;

		void LoadShaders();
		void SetupVertexArrayFormat();
		void SetupVertexArrayBufferBindings();
		void AllocateRenderDataBuffer(uintMem capacity);

		void BuildRenderData();
		void RebuildRenderData();
		void ProcessDirtyComponents();

		void RebuildTextureArray();

		void ScreenAdded(Screen& screen);
		void ScreenRemoved(Screen& screen);
		void NodeCreated(const Screen::NodeCreatedSignal& signal);
		void NodeDestroyed(const Screen::NodeDestroyedSignal& signal);
		void SubtreeEnabledStateChanged(const Screen::SubtreeEnabledStateChangedSignal& signal);

		void AddComponentToDirtyList(RenderComponent& component);
		void RemoveComponentFromDirtyList(RenderComponent& component);
		static RenderInstance GetRenderData(const Node& node, const NodeClipRect& clipRect, const RenderPrimitive& renderPrimitive, uint8 textureIndex);
	};
}
