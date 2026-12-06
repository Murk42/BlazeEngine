#include "pch.h"
#include "Screens/Pages/PanelsImagesPage.h"

PanelsImagesPage::PanelsImagesPage(UI::Node& parent, TestContext& context)
	: TestPage(parent, context, u8"Panels & images",
		u8"Tests panel rendering (corner radius, border thickness, translucency, draw order, rotation) and image rendering "
		u8"(every layout mode and color blending).")
{
	cornerGrid.SetPadding({ .left = 20, .top = 20, .right = 20, .bottom = 20 });
	borderGrid.SetPadding({ .left = 20, .top = 20, .right = 20, .bottom = 20 });
	imageGrid.SetPadding({ .left = 20, .top = 20, .right = 20, .bottom = 20 });
	blendFrameLayout.SetPadding({ .left = 20, .top = 20, .right = 20, .bottom = 20 });
	blendFrameLayout.SetCrossAlignment(UI::LayoutAlignment::Center);
}
UI::ImageStyle PanelsImagesPage::MakeImageStyle(Graphics::Texture2D& texture, UI::ImageLayout layout)
{
	return { .texture = &texture, .layout = layout };
}
void PanelsImagesPage::SetBlendFactor(float blendFactor)
{
	UI::ImageStyle style = blendImage.GetStyle();
	style.blendColor = ColorRGBAf(1.0f, 0.0f, 0.0f, 1.0f);
	style.blendFactor = blendFactor;
	blendImage.SetStyle(style);
}
