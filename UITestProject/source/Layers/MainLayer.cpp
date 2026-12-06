#include "pch.h"
#include "Layers/MainLayer.h"

MainLayer::MainLayer(UI::Engine& uiEngine)
	: uiEngine(uiEngine)
{	 
	
}

MainLayer::~MainLayer()
{
}

void MainLayer::Update() 
{
	//screen.Setup();
}

Input::EventProcessedState MainLayer::OnEvent(const Input::GenericInputEvent& event, bool processed)
{
	if (event.TryProcess([&](const Input::KeyDownEvent& event)
		{
			if (event.key == Input::Key::F11)
			{
				if (event.window.GetWindowPresentMode() == WindowPresentMode::Fullscreen)
					event.window.SetWindowPresentMode(WindowPresentMode::Normal);
				else
					event.window.SetWindowPresentMode(WindowPresentMode::Fullscreen);
				return true;
			}

			switch (event.key)
			{
			case Input::Key::F1: mainScreen.ShowPage(0); return true;
			case Input::Key::F2: mainScreen.ShowPage(1); return true;
			case Input::Key::F3: mainScreen.ShowPage(2); return true;
			case Input::Key::F4: mainScreen.ShowPage(3); return true;
			case Input::Key::F5: mainScreen.ShowPage(4); return true;
			case Input::Key::F6: mainScreen.ShowPage(5); return true;
			default: break;
			}

			return false;
		}))
		return Input::EventProcessedState::Consumed;

	//if (auto result = UISystem.ProcessInputEvent(event, processed))
	//	return result;

	return {};
}
