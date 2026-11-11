#pragma once
#include "BlazeEngine/Core/Common/Color.h"
#include "BlazeEngine/Graphics/Core/IRenderer.h"
#include "BlazeEngine/Graphics/Core/Texture2D.h"

namespace Blaze::UI
{
	class FontGlyphRasterizer;
}

namespace Blaze::Graphics
{
	struct TextRectRenderData
	{
		//The RGB channels of the texture and the color are mixed using the blend parameter.
		//The A channel of the texture and the color are multiplied together with the alpha parameter.
		const Texture2D& texture;
		Vec2f uv1, uv2;
		Vec2f pos, right, up;
		ColorRGBAf color;
		float blend;
		float alpha;
	};

	class BLAZE_API TextRendererBase : public virtual IRenderer
	{
	public:
		virtual void Render(const TextRectRenderData& data) = 0;
		virtual const UI::FontGlyphRasterizer& GetFontGlyphRasterizer() const = 0;
	};
}
