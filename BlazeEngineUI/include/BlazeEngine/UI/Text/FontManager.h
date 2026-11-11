#pragma once
#include "BlazeEngine/Core/Container/Map.h"
#include "BlazeEngine/UI/Text/TextStyle.h"
#include "BlazeEngine/UI/Graphics/Renderers/TextRendererBase.h"
#include "BlazeEngine/UI/Text/FontFace.h"
#include "BlazeEngine/UI/Text/FontAtlas.h"

namespace Blaze::UI
{

	class FontManager
	{
	public:
		class TextFontDataResolver;

		explicit FontManager(Graphics::GraphicsContext& graphicsContext);
		~FontManager();
		
		TextFontDataResolver* AddFontFace(StringView fontFaceName, ResourceRef<FontFace> fontFace);

		TextFontDataResolver* GetFontDataResolver(StringView fontFaceName);

		class TextFontDataResolver : public ITextFontDataResolver
		{
		public:
			TextFontDataResolver(Graphics::GraphicsContext& graphicsContext, ResourceRef<FontFace> fontFace);
			TextFontDataResolver(const TextFontDataResolver&) = delete;
			~TextFontDataResolver() noexcept override;

			TextFontData GetFontData(uint32 fontHeight) const override;

			void SetAtlasSizes(ArrayView<uint32> fontHeights);
			void SetAtlasSizes(ArrayView<uint32> fontHeights, const FontGlyphRasterizer& glyphRasterizer);

			TextFontDataResolver& operator=(const TextFontDataResolver&) = delete;
		private:
			Graphics::GraphicsContext& graphicsContext;
			ResourceRef<FontFace> fontFace;
			mutable Array<FontAtlas> atlases;
			bool atlasesCreatedManually;

			FontAtlas* AllocateAtlas(uint32 fontHeight) const;
			FontAtlas* CreateDefaultAtlas(uint32 fontHeight) const;

			FontAtlas* GetAtlasDataWithFontHeightInMultiplesOf(uint32 fontHeight, uint32 multiples) const;
		};
	private:
		Graphics::GraphicsContext& graphicsContext;
		Map<StringView, TextFontDataResolver> entries;

		bool CheckCache(StringView name, uint32 fontHeight, FontAtlas& atlas);
		void CreateCache(StringView name, uint32 fontHeight, const FontAtlas& atlas);
	};

	
}