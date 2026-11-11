#include "pch.h"
#include "BlazeEngine/Core/Common/Hash.h"
#include "BlazeEngine/UI/Graphics/ImageView.h"

namespace Blaze::UI
{
    ImageView::ImageView(const BitmapView& bitmapView)
	    : reference(bitmapView)
    {
    }
    ImageView::ImageView(const Graphics::Texture2D* texture, Vec2u32 offset, Vec2u32 size)
	    : reference(TextureView { texture, offset, size })
    {
    }
    ImageView::ImageView(const Path& path)
	    : reference(path)
    {
    }
    uint64 ImageView::Hash() const
    {
        return reference.Visit<uint64>(Visitor{
            [](const BitmapView& bitmapView) { return Blaze::Hash<const void*>().Compute(bitmapView.GetPixels()) ^ Blaze::Hash<Vec2u>().Compute(bitmapView.GetSize()); },
            [](const TextureView& view) { return Blaze::Hash<const void*>().Compute(view.texture) ^ Blaze::Hash<Vec2u32>().Compute(view.size) ^ Blaze::Hash<Vec2u32>().Compute(view.offset); },
            [](const Path& path) { return path.Hash(); },
            [] { return 0; }
            });
    }
}