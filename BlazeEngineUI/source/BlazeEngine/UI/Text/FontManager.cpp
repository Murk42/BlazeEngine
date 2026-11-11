#include "pch.h"
#include "BlazeEngine/UI/Text/FontManager.h"
#include "BlazeEngine/Core/File/File.h"
#include "BlazeEngine/UI/Graphics/Renderers/AntialiasedTextRenderer.h"
#include <bit>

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
