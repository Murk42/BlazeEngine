#pragma once
#include "Texture2D.h"
#include "BlazeEngine/Common/Bitmap.h"
#include "BlazeEngine/Core/Math/Vector.h"

namespace Blaze::Graphics
{
	class Texture2DArray
	{
	public:
		virtual ~Texture2DArray() noexcept = default;

		virtual void Create(Vec3u size, BitmapColorFormat colorFormat, BitmapColorComponentType colorComponent) = 0;

		virtual void SetPixels(Vec3u dstOffset, const Texture2D& src, Vec2u srcOffset, Vec2u srcSize) = 0;
		virtual void SetPixels(Vec3u dstOffset, const Texture2DArray& src, Vec3u srcOffset, Vec3u srcSize) = 0;

		virtual void SetPixels(Vec3u offset, BitmapView bm) = 0;

		virtual void SetFilteringOptions(TextureFiltering min, TextureFiltering mag, TextureFiltering mip = TextureFiltering::Nearest) = 0;
		virtual void SetWrappingOptions(TextureWrapping xWrapping, TextureWrapping yWrapping) = 0;
		virtual void SetSwizzlingOptions(TextureSwizzle rSwizzle, TextureSwizzle gSwizzle, TextureSwizzle bSwizzle, TextureSwizzle aSwizzle) = 0;

		virtual Bitmap GetPixels(uint layer) const = 0;
		virtual Bitmap GetPixels(Vec3u offset, Vec2u size) const = 0;

		virtual Vec3u GetSize() const = 0;
	};
}
