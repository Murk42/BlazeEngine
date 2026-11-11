#pragma once
#include "BlazeEngine/Core/Common/Handle.h"
#include "BlazeEngine/Graphics/Core/RendererRegistry.h"
#include "BlazeEngine/Graphics/Core/Texture2D.h"

namespace Blaze::Graphics
{
	class RenderWindow;

	class BLAZE_API GraphicsContext
	{
	public:
		GraphicsContext() = default;
		GraphicsContext(const GraphicsContext& other) = default;
		GraphicsContext(GraphicsContext&& other) noexcept = default;
		virtual ~GraphicsContext() { }

		virtual RenderWindow* GetRenderWindow() const = 0;
		virtual StringView GetImplementationName() const = 0;

		virtual Handle<Texture2D> CreateTexture() = 0;

		inline RendererRegistry& GetRendererRegistry() { return rendererRegistry; }
		inline const RendererRegistry& GetRendererRegistry() const { return rendererRegistry; }


		GraphicsContext& operator=(const GraphicsContext& other) = default;
		GraphicsContext& operator=(GraphicsContext&& other) noexcept = default;
	private:
		RendererRegistry rendererRegistry;
	};
}