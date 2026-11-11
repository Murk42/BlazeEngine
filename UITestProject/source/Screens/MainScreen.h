#pragma once
#include <UI/Nodes.h>

#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2D.h"

using namespace UI::Nodes;

class MainScreen : public UI::Screen
{
public:
	UI::Engine& engine;
	Graphics::OpenGL::Texture2D_OpenGL texture{ "assets/images/Patke.JPG", Graphics::OpenGL::TextureInternalPixelFormat::SRGB24 };
	
	UI::PanelStyle linePanelStyle{
		.fillColor = 0x080808ff_rgba,
		.borderColor = 0x080808ff_rgba,
		.borderThickness = 0.0f,
		.cornerRadius = 0.0f
	};

	SliderStyle sliderStyle{ };
	UI::PanelButtonStyle panelButtonStyle{ .panelStyle = { .borderThickness = 0, .cornerRadius = 3 } };	
	
	Label titleText { *this, {.position = { 10, -2 }, .parentPivot = {0, 1}, .pivot = {0, 1}}, "default32", "Hello, BlazeEngineUI!" };
	
	Label explanationText{ *this, {.position = { 10, -45 }, .parentPivot = {0, 1}, .pivot = {0, 1}, .size = { 800, 200 } }, "default12",
		u8"Hello, this is a long text, it's testing the UI multiline and text wrapping capability.\n"
		u8"The previous sentence is in one line but could be wrapped because it is long. In this line there will be two sentences so maybe it will get wrapped multiple times\n"
		u8"\n"
		u8"This is a separate paragraph\n"
		u8"\n"
		u8"Може да се пише и текст на ћирилици, ови карактери заузимају по два бајта сваки и захтевају посебно третирање.\n"
		u8"Баш сам хтео да подржавам Unicode и ћирилицу.\n"
	};
	
	
	Label windowTitleLabel{ *this, {.position = { 10, -245 }, .parentPivot = { 0, 1 }, .pivot = { 0, 1 }, .size = { 200, 20} }, "default20", "Window title:" };
	Panel windowTitleDecoration{ windowTitleLabel, {.position = { 4, -5 }, .parentPivot = { 1, 0 }, .pivot = { 0, 1 }, .size = { 206, 2 } }, "line" };
	TextInput windowTitleTextInput{ windowTitleLabel, {.position = { 5, 0 }, .parentPivot = { 1, 0.5 }, .pivot = { 0, 0.5f }, .size = { 200, 20} }, "", "default20" };
	FloatInput windowHeightInput{ windowTitleTextInput, {.position = { 0, 0 }, .parentPivot = { 0, 0 }, .pivot = { 0, 1.0f }, .size = { 200, 20} }, 3.0f, "default20" };
	
	PanelButton button{ *this, {.position = { -20, -270 }, .parentPivot = { 0, 1 }, .pivot = { 0, 1 }, .size = { 40, 40} } };

	Slider slider{ *this, {.position = { -20, -320 }, .parentPivot = { 0, 1 }, .pivot = { 0, 1 }, .size = { 200, 20} } };

	Image image{ *this, {.position = { 10, -350 }, .parentPivot = { 0, 1 }, .pivot = { 0, 1 }, .size = {720, 720 * 9 / 16}}, {.texture = &texture }};

	MainScreen(UI::Engine& engine);
};