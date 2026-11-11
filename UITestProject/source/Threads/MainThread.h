#pragma once
#include "BlazeEngine/Graphics/Core/OpenGL/RenderWindow_OpenGL.h"
#include "BlazeEngine/Graphics/Renderers/OpenGL/PanelRenderer_OpenGL.h"
#include "BlazeEngine/Graphics/Renderers/OpenGL/TexturedRectRenderer_OpenGL.h"
#include "BlazeEngine/Graphics/Renderers/OpenGL/Quad2DRenderer_OpenGL.h"

class AppThread : public AppRuntimeThread
{
public:
	AppThread();
private:
	bool exit = false;

	Graphics::RenderWindow_OpenGL window{ WindowCreateOptions{.hidden = true, .pos = {INT_MAX, INT_MAX}, .size = {1600, 1000} } };
	Graphics::GraphicsContext_OpenGL graphicsContext{ window, Graphics::GraphicsContextProperties_OpenGL {.contextFlags = Graphics::ContextFlags::Debug } };

	Graphics::PanelRenderer_OpenGL panelRenderer{ graphicsContext };
	Graphics::TexturedRectRenderer_OpenGL texturedRectRenderer{ graphicsContext };
	Graphics::AntialiasedTextRenderer_OpenGL antialiasedTextRenderer{ graphicsContext };
	Graphics::Quad2DRenderer_OpenGL quad2DRenderer{ graphicsContext };

	UI::Engine uiEngine{ window };

	void Run() override;

	void Render();

	void WindowClosed(const Window::CloseEvent& event);
	Window::CloseEvent::Subscription windowClosedSubscription = window.closeEventDispatcher.Subscribe(this, &AppThread::WindowClosed);
};
