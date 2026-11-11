#pragma once
#include "BlazeEngine/Runtime/IO/Window.h"
#include "BlazeEngine/Graphics/Core/GraphicsContext.h"

namespace Blaze::Graphics
{
	class BLAZE_API RenderWindow : public Window
	{
	public:
		RenderWindow(const WindowCreateOptions& windowOptions);
		~RenderWindow() override = default;

		virtual GraphicsContext* GetGraphicsContext() = 0;
		virtual Handle<GraphicsContext> CreateGraphicsContext() = 0;

		static Handle<RenderWindow> Create(const WindowCreateOptions& windowOptions);
	};
}