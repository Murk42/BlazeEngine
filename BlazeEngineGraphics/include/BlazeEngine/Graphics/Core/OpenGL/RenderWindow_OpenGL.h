#pragma once
#include "BlazeEngine/Graphics/Core/RenderWindow.h"
#include "BlazeEngine/Graphics/Core/OpenGL/GraphicsContext_OpenGL.h"
#include "BlazeEngine/Graphics/Core/OpenGL/RenderWindowFramebuffer_OpenGL.h"

namespace Blaze::Graphics::OpenGL
{
	class GraphicsContext_OpenGL;
	class Semaphore_OpenGL;

	struct RenderWindowOptions_OpenGL
	{
		bool changeViewportAsWindowResizes = true;
		/*
			If this option is set to true then the window will be automatically be made current when created.
			Generally the first created render window for the given graphics context is made current, except if
			the graphics context was created with useSeparateInitWindow equal to true
		*/
	};

	class BLAZE_API RenderWindow_OpenGL : public RenderWindow
	{
	public:
		RenderWindow_OpenGL(const WindowCreateOptions& windowOptions = { }, const RenderWindowOptions_OpenGL& options = { });
		~RenderWindow_OpenGL() override;

		RenderWindowFramebuffer_OpenGL& AcquireNextFramebuffer(Semaphore_OpenGL* semaphore = nullptr);
		void PresentFramebuffer(RenderWindowFramebuffer_OpenGL& framebuffer, ArrayView<Semaphore_OpenGL*> waitSemaphores = { });

		inline GraphicsContext_OpenGL* GetGraphicsContext() override { return graphicsContext; }
		Handle<GraphicsContext> CreateGraphicsContext() override;
	private:
		RenderWindowOptions_OpenGL options;
		RenderWindowFramebuffer_OpenGL framebuffer;
		GraphicsContext_OpenGL* graphicsContext;

		void Resized(const Window::ResizedEvent& event);
		EVENT_SUBSCRIPTION(RenderWindow_OpenGL, Resized, Window::resizedEventDispatcher);

		friend class GraphicsContext_OpenGL;
	};
}
