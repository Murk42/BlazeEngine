#pragma once

class MainThread : public AppGraphicsRuntimeThread
{
public:
	Graphics::OpenGL::GraphicsContext_OpenGL graphicsContext{ { } };
	Graphics::OpenGL::RenderWindow_OpenGL window{ graphicsContext, WindowCreateOptions{.hidden = true }, Graphics::OpenGL::RenderWindowOptions_OpenGL{ } };

	MainThread();

	void Run() override;

	void WindowClosed(const Window::CloseEvent& event);
	EventMemberFunctionTie<&MainThread::WindowClosed> WindowClosedHandler{window.closeEventDispatcher, *this};
private:
	bool exit = false;
};
