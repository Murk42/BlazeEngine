#include "pch.h"
#include "BlazeEngine/Graphics/Core/OpenGL/RenderWindow_OpenGL.h"
#include "BlazeEngine/Graphics/Core/OpenGL/GraphicsContext_OpenGL.h"
#include "BlazeEngine/External/SDL/SDL.h"

namespace Blaze::Graphics::OpenGL
{
	static WindowCreateOptions FilterWindowCreateOptions(const WindowCreateOptions& windowCreateOptions)
	{
		auto copy = windowCreateOptions;
		copy.graphicsAPI = WindowGraphicsAPI::OpenGL;
		return copy;
	}

	RenderWindow_OpenGL::RenderWindow_OpenGL(const WindowCreateOptions& windowOptions, const RenderWindowOptions_OpenGL& options)
		: RenderWindow(FilterWindowCreateOptions(windowOptions)), options(options), framebuffer(0, windowOptions.size), graphicsContext(nullptr)
	{
		if (windowOptions.graphicsAPI != WindowGraphicsAPI::OpenGL && windowOptions.graphicsAPI != WindowGraphicsAPI::Unspecified)
			BLAZE_LOG_WARNING("Created OpenGL render window with graphics API not set to \"OpenGL\" or \"Unspecified\"");
	}
	RenderWindow_OpenGL::~RenderWindow_OpenGL()
	{
	}
	RenderWindowFramebuffer_OpenGL& RenderWindow_OpenGL::AcquireNextFramebuffer(Semaphore_OpenGL* semaphore)
	{
		return this->framebuffer;
	}
	void RenderWindow_OpenGL::PresentFramebuffer(RenderWindowFramebuffer_OpenGL& framebuffer, ArrayView<Semaphore_OpenGL*> waitSemaphores)
	{
		if (GetHandle() == nullptr)
			BLAZE_LOG_FATAL("Window handle is nullptr");

		if (!SDL_GL_SwapWindow(static_cast<SDL_Window*>(GetHandle())))
			BLAZE_LOG_ERROR("SDL_GL_SwapWindow() failed. SDL_Error() returned: \"{}\"", SDL_GetError());
	}

	Handle<GraphicsContext> RenderWindow_OpenGL::CreateGraphicsContext()
	{
		if (graphicsContext != nullptr)
			return { };
		return Handle<GraphicsContext_OpenGL>::Create(*this);
	}

	void RenderWindow_OpenGL::Resized(const Window::ResizedEvent& event)
	{
		if (graphicsContext != nullptr)
		{
			if (options.changeViewportAsWindowResizes)
				graphicsContext->SetRenderArea(Vec2i(), event.size);
		}

		framebuffer.size = event.size;
	}
}