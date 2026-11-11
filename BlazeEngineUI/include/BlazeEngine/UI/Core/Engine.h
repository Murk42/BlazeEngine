#pragma once
#include <BlazeEngine/Core/Container/Array.h>
#include <BlazeEngine/UI/Core/Screen.h>
#include <BlazeEngine/UI/Input/IInputSystem.h>
#include "BlazeEngine/UI/Core/StyleManager.h"
#include "BlazeEngine/Runtime/IO/Window.h"
#include "BlazeEngine/UI/Text/FontManager.h"

namespace Blaze::UI
{
	class Screen;

	class Engine
	{
	public:
		Signaler<Screen&> ScreenAdded;
		Signaler<Screen&> ScreenRemoved;
		Signaler<Screen::NodeCreatedSignal> NodeCreated;
		Signaler<Screen::NodeDestroyedSignal> NodeDestroyed;
		Signaler<Screen::SubtreeEnabledStateChangedSignal> SubtreeEnabledStateChanged;

		explicit Engine(Window& window);
		Engine(const Engine&) = delete;
		Engine(Engine&&) = delete;
		~Engine();

		void Update();

		Input::EventProcessedState ProcessInputEvent(const Input::GenericInputEvent& event);
		void Render(const Graphics::RenderContext& renderContext);

		FontManager& GetFontManager() { return *fontManager; }
		StyleManager& GetStyleManager() { return styleManager; }

		IInputSystem& GetInputSystem();
		IGraphicsSystem& GetGraphicsSystem();

		Engine& operator=(const Engine&) = delete;
		Engine& operator=(Engine&&) = delete;
	private:
		class InputSystem;
		class GraphicsSystem;

		struct ScreenData;

		Window& window;

		Handle<InputSystem> inputSystem;
		Handle<GraphicsSystem> graphicsSystem;
		Array<ScreenData> screenStack;

		Handle<FontManager> fontManager;
		StyleManager styleManager;

		void AddScreen(Screen& screen);
		void RemoveScreen(Screen& screen);

		void WindowResized(const Window::ResizedEvent& event);
		EVENT_SUBSCRIPTION(Engine, WindowResized, window.resizedEventDispatcher);

		void WindowContentScaleChanged(const Window::ContentScaleChangedEvent& event);
		EVENT_SUBSCRIPTION(Engine, WindowContentScaleChanged, window.contentScaleChangedEventDispatcher);

		void OnNodeCreated(const Screen::NodeCreatedSignal& signal);
		void OnNodeDestroyed(const Screen::NodeDestroyedSignal& signal);
		void OnSubtreeEnabledStateChanged(const Screen::SubtreeEnabledStateChangedSignal& signal);

		void RefreshStylesSubtree(Node& node);

		void UpdateScreenSize(Screen& screen, Vec2f size);

		Handle<GraphicsSystem> CreateGraphicsSystem(Window& window);

		friend class Screen;
	};
}
