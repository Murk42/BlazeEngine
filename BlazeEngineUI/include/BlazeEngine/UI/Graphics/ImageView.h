#pragma once
#include "BlazeEngine/Common/Bitmap.h"
#include "BlazeEngine/Core/Common/Variant.h"
#include "BlazeEngine/Graphics/Core/Texture2D.h"

namespace Blaze::UI
{
	class BLAZE_API ImageView
	{
	public:
		struct TextureView
		{
			const Graphics::Texture2D* texture;
			Vec2u32 offset;
			Vec2u32 size;

			bool operator==(const TextureView&) const = default;
		};

		using ValueType = Variant<BitmapView, TextureView, Path>;

		ImageView() = default;
		ImageView(ImageView&&) noexcept = default;
		ImageView(const ImageView&) noexcept = default;
		ImageView(const BitmapView& bitmapView);
		ImageView(const Graphics::Texture2D* texture, Vec2u32 offset, Vec2u32 size);
		ImageView(const Path& path);
		~ImageView() = default;

		uint64 Hash() const;
		const ValueType& GetValue() { return reference; }

		bool operator==(const ImageView& other) const = default;
		bool operator!=(const ImageView& other) const = default;

		ImageView& operator=(const ImageView&) = default;
		ImageView& operator=(ImageView&&) noexcept = default;
	private:
		ValueType reference;
	};
}
