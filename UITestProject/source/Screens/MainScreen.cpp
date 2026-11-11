#include "pch.h"
#include "MainScreen.h"

MainScreen::MainScreen(UI::Engine& engine)
	: Screen(engine), engine(engine)
{
	//auto bm = texture.GetPixels();
	//explanationText.SetWrapWidth(explanationText.GetTransform().size.x);
	//
	//button.SetPressedCallback([]()
	//	{
	//		Console::Write("Button pressed\n");
	//	});
	//
	//windowTitleTextInput.SetTextEnteredCallback([](u8StringView s)
	//	{
	//		Console::Write("Text entered: \"{}\"\n", s);
	//	});
}

