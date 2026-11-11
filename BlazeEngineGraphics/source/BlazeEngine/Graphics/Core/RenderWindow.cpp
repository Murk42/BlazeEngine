#include "pch.h"
#include "BlazeEngine/Graphics/Core/RenderWindow.h"
#include "BlazeEngine/Graphics/Core/OpenGL/RenderWindow_OpenGL.h"

namespace Blaze::Graphics
{
	RenderWindow::RenderWindow(const WindowCreateOptions& windowOptions)
		: Window(windowOptions)
	{
	}
	Handle<RenderWindow> RenderWindow::Create(const WindowCreateOptions& windowOptions)
	{
		switch (windowOptions.graphicsAPI)
		{
		case WindowGraphicsAPI::OpenGL:
			return Handle<OpenGL::RenderWindow_OpenGL>::Create(windowOptions);
		default:
			BLAZE_LOG_ERROR("Trying to create a render window with an unsupported graphics API");
			return { };
		}
	}
}
