#pragma once
#include "BlazeEngine/Core/Math/Vector.h"
#include "BlazeEngine/Core/Container/Map.h"
#include "BlazeEngine/Graphics/Core/GraphicsContext.h"

namespace Blaze::UI
{
	class FontFace;
	class FontGlyphRasterizer;

	struct FontAtlasDescriptor
	{
		const FontFace& fontFace;
		uint32 rasterFontHeight;
		ArrayView<uint32> glyphIndices;
		const FontGlyphRasterizer& glyphRasterizer;
	};

	class BLAZE_API FontAtlas
	{
	public:
		struct UVRect
		{
			Vec2u16 uv1;
			Vec2u16 uv2;
		};

		FontAtlas();
		FontAtlas(FontAtlas&& other) noexcept;
		~FontAtlas();

		void Clear();
		void Create(const FontAtlasDescriptor& descriptor, Graphics::GraphicsContext& graphicsContext);

		void Load(ReadStream& stream, Graphics::GraphicsContext& graphicsContext);
		void Save(WriteStream& stream) const;

		/*
			Retrieves glyphs UV coordinates in the font atlas

			\param glyphIndex   the glyphs index whose UV coordinates to return
			\param uv1         this parameter will be filled wit the lower left point of the character rectangle
			in the font atlas
			\param uv2         this parameter will be filled wit the top right point of the character rectangle
			in the font atlas
			\returns True if there is the requested character in the atlas, false otherwise
		*/
		bool GetGlyphUV(uint32 glyphIndex, Vec2u16& uv1, Vec2u16& uv2) const;
		inline const Handle<Graphics::Texture2D>&  GetTexture() const { return texture; }
		inline uint32 GetRasterFontHeight() const { return rasterFontHeight; }

		FontAtlas& operator=(FontAtlas&& other) noexcept;
	private:
		uint32 rasterFontHeight;
		Handle<Graphics::Texture2D> texture;
		Map<uint32, UVRect> uvs;
	};
}
