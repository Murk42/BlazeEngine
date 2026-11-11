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
			return false;
		}))
		return Input::EventProcessedState::Consumed;

	//if (auto result = UISystem.ProcessInputEvent(event, processed))
	//	return result;

	return {};
}
