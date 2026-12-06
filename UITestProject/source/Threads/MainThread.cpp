#include "pch.h"
#include "Threads/MainThread.h"
#include "Layers/MainLayer.h"

AppThread::AppThread()
{
	graphicsContext.GetRendererRegistry().RegisterRenderer(panelRenderer);
	graphicsContext.GetRendererRegistry().RegisterRenderer(texturedRectRenderer);
	graphicsContext.GetRendererRegistry().RegisterRenderer(antialiasedTextRenderer);
	graphicsContext.GetRendererRegistry().RegisterRenderer(quad2DRenderer);

	AddLayer<MainLayer>(uiEngine);

	auto* defaultFontResolver = uiEngine.GetFontManager().AddFontFace("default", resourceManager.LoadResource<UI::FontFace>(UI::FontFace::LoadDefault()));
	defaultFontResolver->SetAtlasSizes({ 48, 18, 30 });

	uiEngine.GetStyleManager().AddStyle<UI::TextStyle>("default32", { defaultFontResolver, 32, 0x551111ff_rgba });
	uiEngine.GetStyleManager().AddStyle<UI::TextStyle>("default20", { defaultFontResolver, 20, 0xe8e8e8ff_rgba });
	uiEngine.GetStyleManager().AddStyle<UI::TextStyle>("default12", { defaultFontResolver, 12, 0xe8e8e8ff_rgba });
	uiEngine.GetStyleManager().AddStyle<UI::TextStyle>("default16", { defaultFontResolver, 16, 0xe8e8e8ff_rgba });
	uiEngine.GetStyleManager().AddStyle<UI::TextStyle>("default14Dim", { defaultFontResolver, 14, 0x9a9a9aff_rgba });
	uiEngine.GetStyleManager().AddStyle<UI::TextStyle>("default16Good", { defaultFontResolver, 16, 0x6fdc6fff_rgba });
	uiEngine.GetStyleManager().AddStyle<UI::TextStyle>("default16Warn", { defaultFontResolver, 16, 0xf0a040ff_rgba });
	//uiEngine.GetStyleManager().AddStyle<UI::TextStyle>("default6", { defaultFontResolver, 6, 0xe8e8e8ff_rgba });

}

void AppThread::Run()
{
	window.SetHiddenFlag(false);
	
	while (!exit)
	{
		Input::GenericInputEvent event;
		while (window.GetInputEvent(event))
		{
			if (!uiEngine.ProcessInputEvent((event)))
			SendInputEventToLayers(event);
		}

		uiEngine.Update();

		ForEachLayer<AppLayer>([](auto& layer) {
				layer.Update();
			});

		Render();
	}
}
void AppThread::Render()
{
	auto& target = window.AcquireNextFramebuffer();
	target.ClearColor(Vec4u(0, 0, 0, 0));
	target.ClearDepth();

	Graphics::RenderContext_OpenGL renderContext{ target };
	uiEngine.Render(renderContext);

	window.PresentFramebuffer(target);
}
inline void AppThread::WindowClosed(const Window::CloseEvent& event)
{
	exit = true;
}