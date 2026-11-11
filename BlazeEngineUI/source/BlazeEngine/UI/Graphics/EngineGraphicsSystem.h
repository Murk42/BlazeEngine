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
		explicit GraphicsSystem(Engine& engine, Graphics::OpenGL::GraphicsContext_OpenGL& graphicsContext);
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

		Engine& engine;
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
		SIGNAL_SUBSCRIPTION(GraphicsSystem, ScreenAdded, engine.ScreenAdded);
		void ScreenRemoved(Screen& screen);
		SIGNAL_SUBSCRIPTION(GraphicsSystem, ScreenRemoved, engine.ScreenRemoved);
		void NodeCreated(const Screen::NodeCreatedSignal& signal);
		SIGNAL_SUBSCRIPTION(GraphicsSystem, NodeCreated, engine.NodeCreated);
		void NodeDestroyed(const Screen::NodeDestroyedSignal& signal);
		SIGNAL_SUBSCRIPTION(GraphicsSystem, NodeDestroyed, engine.NodeDestroyed);
		void SubtreeEnabledStateChanged(const Screen::SubtreeEnabledStateChangedSignal& signal);
		SIGNAL_SUBSCRIPTION(GraphicsSystem, SubtreeEnabledStateChanged, engine.SubtreeEnabledStateChanged);

		void AddComponentToDirtyList(RenderComponent& component);
		void RemoveComponentFromDirtyList(RenderComponent& component);
		static RenderInstance GetRenderData(const Node& node, const RenderPrimitive& renderPrimitive, uint8 textureIndex);
	};
}
