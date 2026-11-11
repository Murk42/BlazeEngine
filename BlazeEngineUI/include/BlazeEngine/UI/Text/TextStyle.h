#pragma once
#include "FontAtlas.h"
#include "BlazeEngine/Core/Common/Color.h"
#include "BlazeEngine/UI/Graphics/Renderers/TextRendererBase.h"

namespace Blaze::UI
{
	struct TextFontData
	{
		const FontAtlas* atlas = nullptr;
		const FontFace* fontFace = nullptr;

		bool Valid() const { return atlas != nullptr && fontFace != nullptr; }
	};

	class ITextFontDataResolver
	{
	public:
		virtual ~ITextFontDataResolver() noexcept = default;

		virtual TextFontData GetFontData(uint32 fontHeight) const = 0;
	};

	struct TextStyle
	{
		ITextFontDataResolver* fontDataResolver = nullptr;

		uint32 fontHeight = 20;

		ColorRGBAf color = 0xFDFDFDFF_rgba;
		ColorRGBAf cursorColor = 0xFDFDFDFF_rgba;
		ColorRGBAf selectionColor = 0xFDFDFD40_rgba;

		Vec2f cursorRelativeSize = Vec2f(0.08f, 0.8f);

		bool underline : 1 = false;
		bool strikethrough : 1 = false;

		float baselineOffset = 0.0f; //for super-script for example

		TextStyle Scale(float scale) const;

		bool operator==(const TextStyle&) const = default;
		bool operator!=(const TextStyle&) const = default;
	};
}
