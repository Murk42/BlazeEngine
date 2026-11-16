#include "pch.h"
#include "BlazeEngine/UI/Core/Engine.h"
#include "BlazeEngine/Graphics/Core/RenderWindow.h"
#include "BlazeEngine/UI/Graphics/EngineGraphicsSystem.h"
#include "BlazeEngine/UI/Input/EngineInputSystem.h"
#include <ranges>

namespace Blaze::UI
{
	struct Engine::ScreenData
	{
		Screen* screen;
		Screen::NodeCreatedSignal::Subscription nodeCreatedSubscription;
		Screen::NodeDestroyedSignal::Subscription nodeDestroyedSubscription;
		Screen::SubtreeEnabledStateChangedSignal::Subscription nodeEnabledStateChangedSubscription;
	};


	Engine::Engine(Window& window)
		: window(window)
	{
		inputSystem = Handle<InputSystem>::Create(window);
		graphicsSystem = CreateGraphicsSystem(window);
		fontManager = Handle<FontManager>::Create(graphicsSystem->GetGraphicsContext());
	}
	Engine::~Engine() = default;

	void Engine::Update()
	{
		if (styleManager.IsAnyStyleDirty())
		{
			for (auto& screenData : screenStack)
				RefreshStylesSubtree(*screenData.screen);

			styleManager.CleanStyles();
		}

		for (auto& screenData : screenStack)
		{
			if (!screenData.screen->IsEnabled())
				continue;

			screenData.screen->Update();

			if (graphicsSystem)
				graphicsSystem->Clean(*screenData.screen);
		}

	}
	Input::EventProcessedState Engine::ProcessInputEvent(const Input::GenericInputEvent& event)
	{
		if (inputSystem.Empty())
		{
			BLAZE_LOG_ERROR("Input system isn't set");
			return Input::EventProcessedState::NotProcessed;
		}

		event.Visit(Visitor{
			[&](const Input::MouseMotionEvent& event)
			{
				Vec2f mousePos = event.pos;
				mousePos.y = event.window.GetSize().y - mousePos.y;

				Array<Node&> hits;
				Node* blockingNode = nullptr;

				for (auto& screenData : std::views::reverse(screenStack))
				{
					if (screenData.screen->Raycast(mousePos, hits))
					{
						blockingNode = &hits.Last();
						break;
					}
				}

				inputSystem->HandleMouseMotionEvent(event, hits, blockingNode);
			}
			});

		return inputSystem->ProcessInputEvent(event);
	}
	void Engine::Render(const Graphics::RenderContext& renderContext)
	{
		if (!graphicsSystem)
			return;

		graphicsSystem->Render(renderContext);
	}
	IInputSystem& Engine::GetInputSystem()
	{
		return *inputSystem;
	}
	IGraphicsSystem& Engine::GetGraphicsSystem()
	{
		return *graphicsSystem;
	}
	void Engine::AddScreen(Screen& screen)
	{
		ScreenData& screenData = *screenStack.AddBack();
		screenData.screen = &screen;
		screenData.nodeCreatedSubscription = screen.NodeCreated.Subscribe<&Engine::OnNodeCreated>(this);
		screenData.nodeDestroyedSubscription= screen.NodeDestroyed.Subscribe<&Engine::OnNodeDestroyed>(this);
		screenData.nodeEnabledStateChangedSubscription = screen.SubtreeEnabledStateChanged.Subscribe<&Engine::OnSubtreeEnabledStateChanged>(this);

		screenData.screen->SetScale(window.GetContentScale());
		UpdateScreenSize(screen, Vec2f(window.GetSize()) / window.GetContentScale());

		//The systems are notified before the public signal, so they are up to date for its subscribers
		if (graphicsSystem)
			graphicsSystem->ScreenAdded(screen);

		ScreenAdded(screen);
	}
	void Engine::RemoveScreen(Screen& screen)
	{
		if (graphicsSystem)
			graphicsSystem->ScreenRemoved(screen);

		ScreenRemoved(screen);

		screenStack.EraseIf([&](const ScreenData& data) { return data.screen == &screen; });
	}
	void Engine::WindowResized(const Window::ResizedEvent& event)
	{
		for (auto& screenData : screenStack)
			UpdateScreenSize(*screenData.screen, Vec2f(event.size) / window.GetContentScale());
	}
	void Engine::WindowContentScaleChanged(const Window::ContentScaleChangedEvent& event)
	{
		for (auto& screenData : screenStack)
		{
			screenData.screen->SetScale(event.newContentScale);
			UpdateScreenSize(*screenData.screen, Vec2f(window.GetSize()) / event.newContentScale);
		}
	}

	void Engine::OnNodeCreated(const Screen::NodeCreatedSignal& signal)
	{
		if (graphicsSystem)
			graphicsSystem->NodeCreated(signal);

		(void)NodeCreated(signal);
	}
	void Engine::OnNodeDestroyed(const Screen::NodeDestroyedSignal& signal)
	{
		inputSystem->NodeDestroyed(signal);
		if (graphicsSystem)
			graphicsSystem->NodeDestroyed(signal);

		(void)NodeDestroyed(signal);
	}
	void Engine::OnSubtreeEnabledStateChanged(const Screen::SubtreeEnabledStateChangedSignal& signal)
	{
		inputSystem->SubtreeEnabledStateChanged(signal);
		if (graphicsSystem)
			graphicsSystem->SubtreeEnabledStateChanged(signal);

		(void)SubtreeEnabledStateChanged(signal);
	}
	void Engine::RefreshStylesSubtree(Node& node)
	{
		node.UpdateStyles(styleManager);

		for (auto& child : node.GetChildren())
			RefreshStylesSubtree(child);
	}
	void Engine::UpdateScreenSize(Screen& screen, Vec2f size)
	{
		NodeTransform transform = screen.GetTransform();

		transform.size = Vec2f(size);

		screen.SetTransform(transform);
	}
	auto Engine::CreateGraphicsSystem(Window& window) -> Handle<GraphicsSystem>
	{
		const auto renderWindow = dynamic_cast<Graphics::RenderWindow*>(&window);

		if (renderWindow == nullptr)
		{
			BLAZE_LOG_WARNING("A non render-window supplied to a UI engine");
			return { };
		}

		auto* graphicsContext = renderWindow->GetGraphicsContext();

		if (graphicsContext == nullptr)
		{
			BLAZE_LOG_WARNING("A render-window with no graphics context supplied to a UI engine");
			return { };
		}

		return Handle<Engine::GraphicsSystem>::Create(static_cast<Graphics::OpenGL::GraphicsContext_OpenGL&>(*graphicsContext));
	}
}