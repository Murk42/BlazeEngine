#pragma once
#include "Screens/MainScreen.h"

class MainLayer : public AppLayer
{
public:
	MainLayer(UI::Engine& uiEngine);
	~MainLayer() override;
	
	void Update() override;
	Input::EventProcessedState OnEvent(const Input::GenericInputEvent& event, bool processed) override;
private:
	UI::Engine& uiEngine;
	MainScreen mainScreen{ uiEngine };
};