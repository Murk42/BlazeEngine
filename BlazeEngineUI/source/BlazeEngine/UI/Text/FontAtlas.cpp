#include "pch.h"
#include "BlazeEngine/Core/Debug/Logger.h"
#include "BlazeEngine/Core/Common/Stream.h"
#include "BlazeEngine/Core/Resource/ResourceRef.h"
#include "BlazeEngine/UI/Text/FontFace.h"
#include "BlazeEngine/UI/Text/FontAtlas.h"
#include "BlazeEngine/UI/Text/FontGlyphRasterizer.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2D.h"
#include "BlazeEngine/External/rectpack2D/rectpack2D.h"
#include <functional>


namespace Blaze::UI
{
	using CreateAtlasCallback = std::function<void(Vec2u)>;
	using CopyBitmapCallback = std::function<void(uint32, Vec2u, BitmapView)>;

	static bool CreateAtlas(const FontFace& face, uint32 rasterFontHeight, ArrayView<uint32> glyphIndices, const FontGlyphRasterizer& glyphRasterizer, const CreateAtlasCallback& createAtlasCallback, const CopyBitmapCallback& copyBitmapCallback)
	{
		
		constexpr int glyphBitmapExtraPadding = 1;

		std::vector<rect_type> glyphAtlasRects;
		glyphAtlasRects.reserve(glyphIndices.Count());

		struct GlyphLayoutData
		{
			Bitmap bitmap;
			uint32 glyphIndex;
		};
		Array<GlyphLayoutData> glyphs;
		glyphs.ReserveExactly(glyphIndices.Count());

		auto glyphAtlasRectIt = glyphAtlasRects.begin();
		for (auto glyphIndex : glyphIndices)
		{
			Bitmap bitmap = glyphRasterizer.Render(face, rasterFontHeight, glyphIndex);

			if (bitmap.Empty())
				continue;

			Vec2u size = bitmap.GetSize() + Vec2u(glyphBitmapExtraPadding * 2);

			glyphAtlasRects.push_back(rect_type(0, 0, size.x, size.y));
			glyphs.AddBack(GlyphLayoutData{ std::move(bitmap), glyphIndex });
		}

		const auto result_size = PackRects(glyphAtlasRects);

		createAtlasCallback(Vec2u(result_size.w, result_size.h));

		uintMem i = 0;
		for (auto& glyphs : glyphs)
		{
			Vec2u offset = Vec2u(glyphAtlasRects[i].x, glyphAtlasRects[i].y) + Vec2u(glyphBitmapExtraPadding);

			copyBitmapCallback(glyphs.glyphIndex, offset, glyphs.bitmap);

			++i;
		}
	
		return true;
	}

	FontAtlas::FontAtlas() : 
		rasterFontHeight(0)
	{
	}
	FontAtlas::FontAtlas(FontAtlas&& other) noexcept :
		texture(std::move(other.texture)),
		uvs(std::move(other.uvs)),
		rasterFontHeight(std::exchange(other.rasterFontHeight, 0))
	{
	}
	FontAtlas::~FontAtlas()
	{
	}
	void FontAtlas::Clear()
	{
		uvs.Clear();
	}
	void FontAtlas::Create(const FontAtlasDescriptor& descriptor, Graphics::GraphicsContext& graphicsContext)
	{
		auto CreateAtlasCallback = [&](Vec2u size)
			{
				texture = graphicsContext.CreateTexture();
				texture->Create(size, BitmapColorFormat::Red, BitmapColorComponentType::Uint8);
				texture->SetFilteringOptions(Graphics::TextureFiltering::Linear, Graphics::TextureFiltering::Linear);
				texture->SetSwizzlingOptions(Graphics::TextureSwizzle::One, Graphics::TextureSwizzle::One, Graphics::TextureSwizzle::One, Graphics::TextureSwizzle::R);
			};

		auto CopyBitmapCallback = [&](uint32 glyphIndex, Vec2u offset, BitmapView bm)
			{
				Vec2u16 uv1 = Vec2u16(offset);
				Vec2u16 uv2 = Vec2u16(offset + bm.GetSize());

				texture->SetPixels(offset, bm);
				uvs.Insert(glyphIndex, FontAtlas::UVRect({ uv1, uv2 }));
			};

		if (!CreateAtlas(descriptor.fontFace, descriptor.rasterFontHeight, descriptor.glyphIndices, descriptor.glyphRasterizer, CreateAtlasCallback, CopyBitmapCallback))
			BLAZE_LOG_WARNING("Failed to create font atlas");

		this->rasterFontHeight = descriptor.rasterFontHeight;
	}
	void FontAtlas::Load(ReadStream& stream, Graphics::GraphicsContext& graphicsContext)
	{
		Clear();

		uintMem uvCount;
		stream >> rasterFontHeight >> uvCount;

		for (uintMem i = 0; i < uvCount; ++i)
		{
			uint32 glyphIndex;
			UVRect uvRect;

			stream >> glyphIndex >> uvRect;

			uvs.Insert(glyphIndex, uvRect);
		}

		Bitmap bitmap;
		bitmap.Load(stream);

		texture = graphicsContext.CreateTexture();
		texture->Create(bitmap.GetSize(), bitmap.GetColorFormat(), bitmap.GetColorComponentType());
		texture->SetPixels(Vec2u(), bitmap);
		texture->SetFilteringOptions(Graphics::TextureFiltering::Linear, Graphics::TextureFiltering::Linear);
		texture->SetSwizzlingOptions(Graphics::TextureSwizzle::One, Graphics::TextureSwizzle::One, Graphics::TextureSwizzle::One, Graphics::TextureSwizzle::R);
	}
	void FontAtlas::Save(WriteStream& stream) const
	{
		stream << rasterFontHeight << uvs.Count();

		for (auto& pair : uvs)
			stream << pair.key << pair.value;

		auto bitmap = texture->GetPixels(Vec2u(0, 0), texture->GetSize());
		bitmap.Save(stream, "png");
	}
	bool FontAtlas::GetGlyphUV(uint32 glyphIndex, Vec2u16& uv1, Vec2u16& uv2) const
	{
		auto it = uvs.Find(glyphIndex);
		if (it.IsNull())
			return false;

		uv1 = it->value.uv1;
		uv2 = it->value.uv2;

		return true;
	}
	FontAtlas& FontAtlas::operator=(FontAtlas&& other) noexcept
	{
		texture = std::move(other.texture);
		uvs = std::move(other.uvs);
		rasterFontHeight = std::exchange(other.rasterFontHeight, 0);

		return *this;
	}
}