#pragma once
#include "BlazeEngine/UI/Core/Screen.h"
#include "BlazeEngine/UI/Nodes/EmptyNode.h"
#include "BlazeEngine/UI/Nodes/Label.h"
#include "BlazeEngine/UI/Nodes/Panel.h"
#include "BlazeEngine/UI/Nodes/PanelButton.h"
#include "BlazeEngine/UI/Text/FontManager.h"

namespace Blaze
{
	class UIDebugScreen : public UI::Screen
	{
	public:
		UI::Engine& engine;

		UI::Nodes::Label titleLabel{ *this, {.position = {0, 10}, .parentPivot = {0.5, 0}, .pivot = {0.5, 0}}, "default32" };
		UI::Nodes::PanelButton toggleButton{ titleLabel, {.position = {10, 0}, .parentPivot = {1, 0.5}, .pivot = {0, 0.5}, .size { 40, 40 }}, "buttonPanelStyle" };

		UI::Nodes::EmptyNode HUD{ *this, {  } };

		UI::Nodes::Panel mouseInfoPanel{ *this, {.position = {3, -3}, .parentPivot = {0, 1}, .pivot = {0, 1}, .size = { 300, 100 }}, "default12" };
		UI::Nodes::Label mouseInfo{ mouseInfoPanel, {.position = {3, -3}, .parentPivot = {0, 1}, .pivot = {0, 1}, .size = { 0, 0 }},  "default20" };
		
		UIDebugScreen(UI::Engine& engine, UI::FontManager& fontManager);
	};
}