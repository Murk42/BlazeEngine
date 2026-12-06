#include "pch.h"
#include "MainScreen.h"

MainScreen::MainScreen(UI::Engine& engine)
	: Screen(engine), engine(engine)
{
	RegisterStyles();

	screenLayout.SetCrossAlignment(UI::LayoutAlignment::Stretch);

	navigationLayout.SetPadding({ .left = NavigationBarPadding });
	navigationLayout.SetCrossAlignment(UI::LayoutAlignment::Center);

	statusLayout.SetPadding({ .left = 10 });
	statusLayout.SetCrossAlignment(UI::LayoutAlignment::Center);

	for (uintMem i = 0; i < PageCount; ++i)
		navigationButtons[i].SetPressedCallback([this, i]() { ShowPage(i); });

	previousPageButton.SetPressedCallback([this]() { ShowPreviousPage(); });
	nextPageButton.SetPressedCallback([this]() { ShowNextPage(); });

	ShowPage(0);
}
void MainScreen::ShowPage(uintMem index)
{
	if (index >= PageCount)
		return;

	currentPage = index;

	for (uintMem i = 0; i < PageCount; ++i)
		pages[i]->SetEnabledFlag(i == index);

	//Same x as the page's button in the navigation layout
	UI::NodeTransform indicatorTransform = navigationIndicator.GetTransform();
	indicatorTransform.position.x = NavigationBarPadding + static_cast<float>(index) * (NavigationButtonWidth + NavigationButtonSpacing);
	navigationIndicator.SetTransform(indicatorTransform);

	pageNumberLabel.SetText(ToU8(Format("Page {} / {}", index + 1, PageCount)));
}
void MainScreen::ShowNextPage()
{
	ShowPage((currentPage + 1) % PageCount);
}
void MainScreen::ShowPreviousPage()
{
	ShowPage((currentPage + PageCount - 1) % PageCount);
}
void MainScreen::SetStatus(u8String text)
{
	u8String statusText = u8"Last event: ";
	statusText += text;
	statusLabel.SetText(std::move(statusText));
}
void MainScreen::RegisterStyles()
{
	UI::StyleManager& styleManager = engine.GetStyleManager();

	auto AddPanelStyle = [&](UI::StyleID id, ColorRGBAf fillColor, ColorRGBAf borderColor, float borderThickness, float cornerRadius)
		{
			styleManager.AddStyle<UI::PanelStyle>(id, { .fillColor = fillColor, .borderColor = borderColor, .borderThickness = borderThickness, .cornerRadius = cornerRadius });
		};

	//Layout
	AddPanelStyle("test.navigationBar", 0x18191dff_rgba, 0x18191dff_rgba, 0, 0);
	AddPanelStyle("test.navigationIndicator", 0x4c8dffff_rgba, 0x4c8dffff_rgba, 0, 0);
	AddPanelStyle("test.statusBar", 0x18191dff_rgba, 0x18191dff_rgba, 0, 0);
	AddPanelStyle("test.frame", 0x1c1e23ff_rgba, 0x3a3d45ff_rgba, 1, 4);
	AddPanelStyle("test.line", 0x4c8dffff_rgba, 0x4c8dffff_rgba, 0, 0);

	//Generic boxes
	AddPanelStyle("test.box", 0x3060a0ff_rgba, 0x9cc0ffff_rgba, 1, 3);
	AddPanelStyle("test.boxAlt", 0xc07030ff_rgba, 0xffd0a0ff_rgba, 1, 3);
	AddPanelStyle("test.boxGreen", 0x409050ff_rgba, 0xb0f0b0ff_rgba, 1, 3);
	AddPanelStyle("test.overlay", 0xc0404080_rgba, 0xff8080ff_rgba, 1, 3);

	//Clipping viewports
	AddPanelStyle("test.clip", 0x101216ff_rgba, 0x4c8dffff_rgba, 2, 0);
	AddPanelStyle("test.clipInner", 0x14161aff_rgba, 0xf0a040ff_rgba, 2, 0);

	//Corner radius and border thickness
	AddPanelStyle("test.r0", 0x3060a0ff_rgba, 0x9cc0ffff_rgba, 1, 0);
	AddPanelStyle("test.r5", 0x3060a0ff_rgba, 0x9cc0ffff_rgba, 1, 5);
	AddPanelStyle("test.r15", 0x3060a0ff_rgba, 0x9cc0ffff_rgba, 1, 15);
	AddPanelStyle("test.r40", 0x3060a0ff_rgba, 0x9cc0ffff_rgba, 1, 40);
	AddPanelStyle("test.b0", 0x2a2d34ff_rgba, 0xe8e8e8ff_rgba, 0, 6);
	AddPanelStyle("test.b1", 0x2a2d34ff_rgba, 0xe8e8e8ff_rgba, 1, 6);
	AddPanelStyle("test.b3", 0x2a2d34ff_rgba, 0xe8e8e8ff_rgba, 3, 6);
	AddPanelStyle("test.b8", 0x2a2d34ff_rgba, 0xe8e8e8ff_rgba, 8, 6);

	//Translucency
	AddPanelStyle("test.translucentBlue", 0x3060a0a0_rgba, 0x9cc0ffff_rgba, 1, 4);
	AddPanelStyle("test.translucentOrange", 0xc07030a0_rgba, 0xffd0a0ff_rgba, 1, 4);
	AddPanelStyle("test.translucentGreen", 0x409050a0_rgba, 0xb0f0b0ff_rgba, 1, 4);

	//Images
	AddPanelStyle("test.imageFrame", 0x000000ff_rgba, 0x5a5f6aff_rgba, 1, 0);

	//Buttons
	styleManager.AddStyle<UI::LabeledButtonStyle>("test.button", {
		.panelStyle = { .fillColor = 0x2a2d34ff_rgba, .borderColor = 0x5a5f6aff_rgba, .borderThickness = 1, .cornerRadius = 4 },
		.textStyle = "default16"
		});
	styleManager.AddStyle<UI::PanelButtonStyle>("test.panelButton", {
		.panelStyle = { .fillColor = 0x3060a0ff_rgba, .borderColor = 0x9cc0ffff_rgba, .borderThickness = 1, .cornerRadius = 6 }
		});
}
