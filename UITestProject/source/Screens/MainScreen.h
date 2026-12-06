#pragma once
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2D.h"

#include "Screens/Pages/TestPage.h"
#include "Screens/Pages/TransformsPage.h"
#include "Screens/Pages/ClippingPage.h"
#include "Screens/Pages/InputPage.h"
#include "Screens/Pages/TextPage.h"
#include "Screens/Pages/PanelsImagesPage.h"
#include "Screens/Pages/LayoutPage.h"

/*
	Visual UI test. Every page tests one area of the UI, and every test section states what it should look like.
	Switch pages with the navigation bar, the Prev/Next buttons, or F1-F6.
*/
class MainScreen : public UI::Screen
{
public:
	static constexpr uintMem PageCount = 6;
	static constexpr float NavigationButtonWidth = 170.0f;
	static constexpr float NavigationButtonSpacing = 10.0f;
	static constexpr float NavigationBarPadding = 10.0f;

	MainScreen(UI::Engine& engine);

	void ShowPage(uintMem index);
	void ShowNextPage();
	void ShowPreviousPage();

	void SetStatus(u8String text);
private:
	UI::Engine& engine;
	Graphics::OpenGL::Texture2D_OpenGL texture{ "assets/images/Patke.JPG", Graphics::OpenGL::TextureInternalPixelFormat::SRGB24 };
	TestContext context{ engine, texture, [this](u8String text) { SetStatus(std::move(text)); } };

	//Navigation bar
	//Navigation bar, as wide as the screen
	UI::Nodes::Panel navigationBar{ *this, Size(0, 44), "test.navigationBar" };
	UI::Nodes::LabeledButton navigationButtons[PageCount]{
		{ navigationBar, Size(NavigationButtonWidth, 30), "test.button", u8"F1 Transforms" },
		{ navigationBar, Size(NavigationButtonWidth, 30), "test.button", u8"F2 Clipping" },
		{ navigationBar, Size(NavigationButtonWidth, 30), "test.button", u8"F3 Input" },
		{ navigationBar, Size(NavigationButtonWidth, 30), "test.button", u8"F4 Text" },
		{ navigationBar, Size(NavigationButtonWidth, 30), "test.button", u8"F5 Panels & images" },
		{ navigationBar, Size(NavigationButtonWidth, 30), "test.button", u8"F6 Layout" },
	};
	//Not an item, it's moved under the current page's button
	UI::Nodes::Panel navigationIndicator{ navigationBar, { .position = { 0, 2 }, .parentPivot = { 0, 0 }, .pivot = { 0, 0 }, .size = { NavigationButtonWidth, 3 } }, "test.navigationIndicator" };
	UI::Nodes::LabeledButton previousPageButton{ navigationBar, Size(NavigationButtonWidth, 30), "test.button", u8"< Prev" };
	UI::Nodes::LabeledButton nextPageButton{ navigationBar, Size(NavigationButtonWidth, 30), "test.button", u8"Next >" };
	UI::Nodes::Label pageNumberLabel{ navigationBar, UI::NodeTransform(), "default16", u8"" };
	UI::StackLayout navigationLayout{ navigationBar, { .direction = Horizontal, .spacing = NavigationButtonSpacing }, { { navigationButtons[0] }, { navigationButtons[1] }, { navigationButtons[2] }, { navigationButtons[3] }, { navigationButtons[4] }, { navigationButtons[5] }, { previousPageButton }, { nextPageButton }, { pageNumberLabel } } };

	//Pages, all anchored to the page area's top-left, only the current one is enabled. The area takes the screen's height
	//left between the bars
	UI::Nodes::EmptyNode pageArea{ *this, Size(0, 0) };
	TransformsPage transformsPage{ pageArea, context };
	ClippingPage clippingPage{ pageArea, context };
	InputPage inputPage{ pageArea, context };
	TextPage textPage{ pageArea, context };
	PanelsImagesPage panelsImagesPage{ pageArea, context };
	LayoutPage layoutPage{ pageArea, context };
	TestPage* pages[PageCount]{ &transformsPage, &clippingPage, &inputPage, &textPage, &panelsImagesPage, &layoutPage };
	uintMem currentPage = 0;

	//Status bar, as wide as the screen
	UI::Nodes::Panel statusBar{ *this, Size(0, 30), "test.statusBar" };
	UI::Nodes::Label statusLabel{ statusBar, UI::NodeTransform(), "default16", u8"Last event: none" };
	UI::StackLayout statusLayout{ statusBar, { .direction = Horizontal, .spacing = 0.0f }, { { statusLabel } } };

	//Bars at the top and bottom, the page area between them
	UI::StackLayout screenLayout{ *this, { .direction = Vertical, .spacing = 0.0f }, { { navigationBar }, { pageArea, 1 }, { statusBar } } };

	void RegisterStyles();
};
