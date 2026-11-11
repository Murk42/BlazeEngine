#pragma once
#include "BlazeEngine/Runtime/App/AppLayer.h"
#include "BlazeEngine/UI/Core/Engine.h"
#include "BlazeEngine/UI/Text/FontManager.h"

namespace Blaze
{
	class UIDebugScreen;

	class UIDebugLayer : public AppLayer
	{
	public:
		UIDebugLayer(UI::Engine& engine);
		~UIDebugLayer();

		void Update() override;
		Input::EventProcessedState OnEvent(const Input::GenericInputEvent& event, bool processed) override;
	private:
		Handle<UI::Screen> screen;
	};
}