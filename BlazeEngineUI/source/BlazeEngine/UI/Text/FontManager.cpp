#include "pch.h"
#include "BlazeEngine/UI/Text/FontManager.h"
#include "BlazeEngine/Core/File/File.h"
#include "BlazeEngine/UI/Graphics/Renderers/AntialiasedTextRenderer.h"
#include <bit>
#include <harfbuzz/hb-ft.h>

#include "BlazeEngine/UI/Core/StyleID.h"

namespace Blaze::UI
{
	FontManager::FontManager(Graphics::GraphicsContext& graphicsContext)
		: graphicsContext(graphicsContext)
	{
	}
	FontManager::~FontManager()
	{
	}
	auto FontManager::AddFontFace(StringView fontFaceName, ResourceRef<FontFace> fontFace) -> TextFontDataResolver*
	{
		auto[it, inserted] = entries.Insert(fontFaceName, graphicsContext, std::move(fontFace));

		return &it->value;
	}
	auto FontManager::GetFontDataResolver(StringView fontFaceName) -> TextFontDataResolver*
	{
		if (fontFaceName.Empty())
			return nullptr;

		auto it = entries.Find(fontFaceName);

		if (it.IsNull())
			return nullptr;

		return &it->value;
	}
	bool FontManager::CheckCache(StringView name, uint32 fontHeight, FontAtlas& atlas)
	{
		Blaze::File file{ Path(Format("cache/{}_{}.bzatlas", name, fontHeight)), FileAccessPermission::Read };

		if (!file.IsOpen())
			return false;
		
		atlas.Load(file, graphicsContext);
		return true;
	}
	void FontManager::CreateCache(StringView name, uint32 fontHeight, const FontAtlas& atlas)
	{
		Blaze::File file{ Path(Format("cache/{}_{}.bzatlas", name, fontHeight)), FileAccessPermission::Write };
		atlas.Save(file);
	}

	FontManager::TextFontDataResolver::TextFontDataResolver(Graphics::GraphicsContext& graphicsContext, ResourceRef<FontFace> fontFace)
		: graphicsContext(graphicsContext), fontFace(std::move(fontFace)), atlasesCreatedManually(false)
	{
	}

	FontManager::TextFontDataResolver::~TextFontDataResolver() noexcept
	{
		//Entries are erased when their last handle is released, so any left over are still referenced
		if (fontSizeCaches.Count() != 0)
			BLAZE_LOG_ERROR("Destroying a FontManager::TextFontDataResolver while {} of its font sizes are still referenced by FontSizeHandles. Releasing them later is invalid, destroy the UI nodes before the FontManager", fontSizeCaches.Count());

		for (auto& [fontHeight, fontSizeCache] : fontSizeCaches)
			hb_font_destroy((hb_font_t*)fontSizeCache.harfBuzzFont);
	}

	TextFontData FontManager::TextFontDataResolver::GetFontData(uint32 fontHeight) const
	{
		const FontAtlas* atlas = nullptr;

		if (atlasesCreatedManually)
		{
			if (fontHeight == 0 || atlases.Empty())
				return { };

			uintMem i = 0;

			for (; i < atlases.Count(); ++i)
				if (atlases[i].GetRasterFontHeight() >= fontHeight)
					break;

			if (i == atlases.Count())
				--i;

			atlas = &atlases[i];
		}
		else
		{
			if (fontHeight == 0 || atlases.Empty())
				return { };


			if (fontHeight <= 8)
			{
				if (atlases[0].GetRasterFontHeight() == 8)
					atlas = &atlases[0];
				else
					atlas = CreateDefaultAtlas(8);
			}
			else
			{
				int exponent = std::bit_width(fontHeight - 1); //returns the exponent of the next power of 2 (5->3, 8->3, 9->4)

				atlas = GetAtlasDataWithFontHeightInMultiplesOf(fontHeight, 1 << (exponent - 3));
			}
		}

		if (atlas == nullptr)
			return { };

		return {
			.atlas = atlas,
			.fontFace = fontFace.GetValue()
		};
	}

	FontSizeHandle FontManager::TextFontDataResolver::AcquireFontSize(uint32 fontHeight) const
	{
		if (fontFace.IsNull() || !fontFace->IsValidFontFace())
			return { };

		FontSizeCache& fontSizeCache = fontSizeCaches.Insert(fontHeight).iterator->value;
		fontSizeCache.fontHeight = fontHeight;
		++fontSizeCache.referenceCount;

		return FontSizeHandle(*this, &fontSizeCache);
	}

	void FontManager::TextFontDataResolver::ReleaseFontSize(void* entry) const
	{
		FontSizeCache& fontSizeCache = *static_cast<FontSizeCache*>(entry);

		if (--fontSizeCache.referenceCount != 0)
			return;

		hb_font_destroy((hb_font_t*)fontSizeCache.harfBuzzFont);

		const uint32 fontHeight = fontSizeCache.fontHeight;
		fontSizeCaches.Erase(fontHeight);
	}

	GlyphMetrics FontManager::TextFontDataResolver::GetGlyphMetrics(void* entry, uint32 glyphIndex) const
	{
		FontSizeCache& fontSizeCache = *static_cast<FontSizeCache*>(entry);

		auto it = fontSizeCache.glyphMetrics.Find(glyphIndex);

		if (!it.IsNull())
			return it->value;

		FT_Face face = (FT_Face)fontFace->GetHandle();
		FT_Set_Pixel_Sizes(face, static_cast<FT_UInt>(fontSizeCache.fontHeight), 0);
		FT_Error error = FT_Load_Glyph(face, glyphIndex, FT_LOAD_COMPUTE_METRICS | FT_LOAD_NO_BITMAP);

		GlyphMetrics metrics{
			.horiBearingX = static_cast<int32>(face->glyph->metrics.horiBearingX),
			.horiBearingY = static_cast<int32>(face->glyph->metrics.horiBearingY),
			.width = static_cast<int32>(face->glyph->metrics.width),
			.height = static_cast<int32>(face->glyph->metrics.height),
		};

		//On error the glyph slot still holds the previously loaded glyph, so don't cache that
		if (error == 0)
			fontSizeCache.glyphMetrics.Insert(glyphIndex, metrics);

		return metrics;
	}

	void* FontManager::TextFontDataResolver::GetHarfBuzzFont(void* entry) const
	{
		FontSizeCache& fontSizeCache = *static_cast<FontSizeCache*>(entry);
		FT_Face face = (FT_Face)fontFace->GetHandle();

		FT_Set_Pixel_Sizes(face, static_cast<FT_UInt>(fontSizeCache.fontHeight), 0);

		//The FT_Face is shared by all sizes, so a cached hb_font has to re-read the size set above
		if (fontSizeCache.harfBuzzFont == nullptr)
			fontSizeCache.harfBuzzFont = hb_ft_font_create_referenced(face);
		else
			hb_ft_font_changed((hb_font_t*)fontSizeCache.harfBuzzFont);

		return fontSizeCache.harfBuzzFont;
	}

	void FontManager::TextFontDataResolver::SetAtlasSizes(ArrayView<uint32> fontHeights)
	{
		FontGlyphRasterizers::AntialiasedFontGlyphRasterizer glyphRasterizer;
		SetAtlasSizes(fontHeights, glyphRasterizer);
	}

	void FontManager::TextFontDataResolver::SetAtlasSizes(ArrayView<uint32> fontHeights, const FontGlyphRasterizer& glyphRasterizer)
	{
		if (fontFace.IsNull())
		{
			BLAZE_LOG_ERROR("Creating atlases in a FontManager::TextFontDataResolver but font face is null");
			return;
		}

		atlasesCreatedManually = true;

		for (auto& fontHeight : fontHeights)
		{
			FontAtlas* fontAtlas = AllocateAtlas(fontHeight);

			if (fontAtlas == nullptr || fontAtlas->GetRasterFontHeight() != 0)
				continue;

			auto glyphIndices = fontFace->GetAllGlyphsInidices();

			FontAtlasDescriptor descriptor{
				.fontFace = *fontFace.GetValue(),
				.rasterFontHeight = fontHeight,
				.glyphIndices = glyphIndices,
				.glyphRasterizer = glyphRasterizer,
			};

			//if (CheckCache(fontHeight, atlases->atlas))
			//	return true;

			fontAtlas->Create(descriptor, graphicsContext);

			//CreateCache(fontFaceName, fontHeight, atlases->atlas);
		}
	}

	auto FontManager::TextFontDataResolver::AllocateAtlas(uint32 fontHeight) const-> FontAtlas*
	{
		for (uintMem i = 0; i < atlases.Count(); ++i)
		{
			FontAtlas& atlas = atlases[i];

			if (atlas.GetRasterFontHeight() == fontHeight)
				return &atlases[i];
			else if (atlas.GetRasterFontHeight() > fontHeight)
				return atlases.AddAt(i);
		}

		return atlases.AddBack();
	}
	auto FontManager::TextFontDataResolver::CreateDefaultAtlas(uint32 fontHeight) const -> FontAtlas*
	{
		if (fontFace.IsNull())
		{
			BLAZE_LOG_ERROR("Creating a atlas in a FontManager::TextFontDataResolver but font face is null");
			return nullptr;
		}

		FontAtlas* fontAtlas = AllocateAtlas(fontHeight);

		if (fontAtlas == nullptr)
			return nullptr;

		auto glyphIndices = fontFace->GetAllGlyphsInidices();

		FontGlyphRasterizers::AntialiasedFontGlyphRasterizer glyphRasterizer;
		FontAtlasDescriptor descriptor{
			.fontFace = *fontFace.GetValue(),
			.rasterFontHeight = fontHeight,
			.glyphIndices = glyphIndices,
			.glyphRasterizer = glyphRasterizer,
		};


		fontAtlas->Create(descriptor, graphicsContext);

		return fontAtlas;
	}
	auto FontManager::TextFontDataResolver::GetAtlasDataWithFontHeightInMultiplesOf(uint32 fontHeight, uint32 multiples) const-> FontAtlas*
	{
		//round up to a multiple
		fontHeight = (fontHeight + multiples - 1) / multiples * multiples;

		for (auto& it : atlases)
		{
			if (it.GetRasterFontHeight() > fontHeight)
				break;

			if (it.GetRasterFontHeight() == fontHeight)
				return &it;
		}

		return CreateDefaultAtlas(fontHeight);
	}

}
