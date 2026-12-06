#pragma once
#include "FontAtlas.h"
#include "BlazeEngine/Core/Common/Color.h"
#include "BlazeEngine/UI/Graphics/Renderers/TextRendererBase.h"
#include <utility>

namespace Blaze::UI
{
	struct TextFontData
	{
		const FontAtlas* atlas = nullptr;
		const FontFace* fontFace = nullptr;

		bool Valid() const { return atlas != nullptr && fontFace != nullptr; }
	};

	//FreeType glyph metrics in 26.6 fixed point
	struct GlyphMetrics
	{
		int32 horiBearingX = 0;
		int32 horiBearingY = 0;
		int32 width = 0;
		int32 height = 0;
	};

	class FontSizeHandle;

	class ITextFontDataResolver
	{
	public:
		virtual ~ITextFontDataResolver() noexcept = default;

		virtual TextFontData GetFontData(uint32 fontHeight) const = 0;
		//Returns a handle to the shaping data of the font face at the given pixel size, or an empty handle if
		//the font face is invalid. All handles must be released before the resolver is destroyed
		virtual FontSizeHandle AcquireFontSize(uint32 fontHeight) const = 0;
	protected:
		//Called through FontSizeHandle with the entry the resolver created it with
		virtual void ReleaseFontSize(void* entry) const = 0;
		virtual GlyphMetrics GetGlyphMetrics(void* entry, uint32 glyphIndex) const = 0;
		virtual void* GetHarfBuzzFont(void* entry) const = 0;

		friend class FontSizeHandle;
	};

	/*
		Keeps the cached shaping data (HarfBuzz font, glyph metrics) of a font face at one pixel size alive. The data
		is shared by all handles to the same resolver and size, and freed when the last of them is released.
	*/
	class FontSizeHandle
	{
	public:
		FontSizeHandle() = default;
		//Used by resolvers, the entry must already be referenced for this handle
		FontSizeHandle(const ITextFontDataResolver& resolver, void* entry) : resolver(&resolver), entry(entry) { }
		FontSizeHandle(const FontSizeHandle&) = delete;
		FontSizeHandle(FontSizeHandle&& other) noexcept : resolver(std::exchange(other.resolver, nullptr)), entry(std::exchange(other.entry, nullptr)) { }
		~FontSizeHandle() { Release(); }

		void Release()
		{
			if (resolver != nullptr)
				resolver->ReleaseFontSize(entry);

			resolver = nullptr;
			entry = nullptr;
		}

		//Metrics of FT_Load_Glyph(FT_LOAD_COMPUTE_METRICS | FT_LOAD_NO_BITMAP) at the pixel size, cached
		GlyphMetrics GetGlyphMetrics(uint32 glyphIndex) const { return resolver != nullptr ? resolver->GetGlyphMetrics(entry, glyphIndex) : GlyphMetrics{ }; }
		//Returns a hb_font_t* set up for the pixel size, or nullptr. Only valid for shaping until the font face size
		//is changed by someone else
		void* GetHarfBuzzFont() const { return resolver != nullptr ? resolver->GetHarfBuzzFont(entry) : nullptr; }

		FontSizeHandle& operator=(const FontSizeHandle&) = delete;
		//The other handle is acquired before this one is released, so assigning a handle to the same size keeps its data
		FontSizeHandle& operator=(FontSizeHandle&& other) noexcept
		{
			if (this != &other)
			{
				Release();
				resolver = std::exchange(other.resolver, nullptr);
				entry = std::exchange(other.entry, nullptr);
			}

			return *this;
		}
	private:
		const ITextFontDataResolver* resolver = nullptr;
		void* entry = nullptr;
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
