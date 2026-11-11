#pragma once
#include "BlazeEngine/Common/Bitmap.h"
#include "BlazeEngine/Core/Math/Vector.h"

namespace Blaze::Graphics
{
	enum class TextureWrapping
	{
		ClampToBorder = 0x812D,
		ClampToEdge = 0x812F,
		MirroredRepeat = 0x8370,
		Repeat = 0x2901,
	};
	enum class TextureFiltering
	{
		Nearest = 0x2600,
		Linear = 0x2601,
	};

	enum class TextureSwizzle
	{
		R, G, B, A, One, Zero
	};

	class Texture2D
	{
	public:
		virtual ~Texture2D() noexcept = default;

		virtual void Load(const Path& path) = 0;

		virtual void Create(Vec2u size, BitmapColorFormat colorFormat, BitmapColorComponentType colorComponent) = 0;

		virtual void SetPixels(Vec2u dstOffset, Texture2D& src, Vec2u srcOffset, Vec2u srcSize) = 0;

		virtual void SetPixels(Vec2u offset, BitmapView bm) = 0;

		virtual void SetFilteringOptions(TextureFiltering min, TextureFiltering mag, TextureFiltering mip = TextureFiltering::Nearest) = 0;
		virtual void SetWrappingOptions(TextureWrapping xWrapping, TextureWrapping yWrapping) = 0;
		virtual void SetSwizzlingOptions(TextureSwizzle rSwizzle, TextureSwizzle gSwizzle, TextureSwizzle bSwizzle, TextureSwizzle aSwizzle) = 0;

		virtual Bitmap GetPixels() const = 0;
		virtual Bitmap GetPixels(Vec2u offset, Vec2u size) const = 0;

		virtual Vec2u GetSize() const = 0;
	};
}
