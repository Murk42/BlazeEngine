#include "pch.h"
#include "Screens/Pages/InputPage.h"

InputPage::InputPage(UI::Node& parent, TestContext& context)
	: TestPage(parent, context, u8"Input & widgets",
		u8"Tests the interactive widgets: buttons, the slider, text and float inputs, and whether overlapping nodes block hits "
		u8"from reaching the nodes behind them. Every interaction is reported in the status bar.")
{
	buttonFrameLayout.SetPadding({ .left = 20, .top = 20, .right = 20, .bottom = 20 });
	panelButtonRowLayout.SetCrossAlignment(UI::LayoutAlignment::Center);
	labeledButtonRowLayout.SetCrossAlignment(UI::LayoutAlignment::Center);
	sliderFrameLayout.SetPadding({ .left = 20, .top = 20, .right = 20, .bottom = 20 });
	textInputFrameLayout.SetPadding({ .left = 20, .top = 20, .right = 20, .bottom = 20 });
	textInputGridLayout.SetSizing(UI::LayoutSizing::FitContent, UI::LayoutSizing::FitContent);
	textInputGridLayout.SetAlignment(UI::LayoutAlignment::Start, UI::LayoutAlignment::Center);

	panelButton.SetPressedCallback([this]()
		{
			++panelButtonPressCount;
			panelButtonCountLabel.SetText(ToU8(Format("Pressed {} times", panelButtonPressCount)));
			this->context.setStatus(u8"Input: panel button pressed");
		});
	labeledButton.SetPressedCallback([this]()
		{
			++labeledButtonPressCount;
			labeledButtonCountLabel.SetText(ToU8(Format("Pressed {} times", labeledButtonPressCount)));
			this->context.setStatus(u8"Input: labeled button pressed");
		});

	slider.SetValueChangedCallback([this](float value)
		{
			sliderValueLabel.SetText(ToU8(Format("Value: {.2f}", value)));
		});
	sliderSet0Button.SetPressedCallback([this]() { slider.SetValue(0.0f); });
	sliderSetHalfButton.SetPressedCallback([this]() { slider.SetValue(0.5f); });
	sliderSet1Button.SetPressedCallback([this]() { slider.SetValue(1.0f); });

	textInput.TextEntered += [this](u8StringView text)
		{
			u8String labelText = u8"Entered: \"";
			labelText += text;
			labelText += u8"\"";
			textEnteredLabel.SetText(labelText);

			u8String statusText = u8"Input: text entered \"";
			statusText += text;
			statusText += u8"\"";
			this->context.setStatus(std::move(statusText));
		};
	floatInput.ValueEntered += [this](float value)
		{
			floatEnteredLabel.SetText(ToU8(Format("Entered value: {.3f}", value)));
			this->context.setStatus(ToU8(Format("Input: float entered {.3f}", value)));
		};

	overlayTargetButton.SetPressedCallback([this]() { this->context.setStatus(u8"Input: button under overlay pressed"); });
	overlayToggleButton.SetPressedCallback([this]()
		{
			const bool blocks = !overlay.GetBlocksHitTestFlag();
			overlay.SetBlocksHitTestFlag(blocks);

			if (blocks)
			{
				overlayToggleButton.SetText(u8"Overlay blocks hits: ON");
				this->context.setStatus(u8"Input: overlay now blocks hits");
			}
			else
			{
				overlayToggleButton.SetText(u8"Overlay blocks hits: OFF");
				this->context.setStatus(u8"Input: overlay no longer blocks hits");
			}
		});

	nonBlockingLabel.SetBlocksHitTestFlag(false);
	nonBlockingTargetButton.SetPressedCallback([this]() { this->context.setStatus(u8"Input: button under non-blocking label pressed"); });
	blockingTargetButton.SetPressedCallback([this]() { this->context.setStatus(u8"Input: button under blocking label pressed"); });
}
