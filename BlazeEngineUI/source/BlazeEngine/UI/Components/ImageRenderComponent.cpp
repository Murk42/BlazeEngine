#include "pch.h"
#include "BlazeEngine/UI/Components/ImageRenderComponent.h"

#include "BlazeEngine/Core/Common/Rect.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2D.h"
#include <cmath>

namespace Blaze::UI
{
	ImageRenderComponent::ImageRenderComponent(Node& node)
		: RenderComponent(node), style()
	{
	}

	ImageRenderComponent::ImageRenderComponent(Node& node, ImageStyle imageStyle)
		: RenderComponent(node), style(std::move(imageStyle))
	{
		MarkDirty();
	}
	void ImageRenderComponent::GetRenderPrimitives(IRenderPrimitiveList& renderPrimitiveList)
	{
		Vec2f renderOffset, renderSize, renderUV1, renderUV2;
		CalculateRenderLayout(renderOffset, renderSize, renderUV1, renderUV2);

		renderPrimitiveList.Add(RenderPrimitive{
			.offset = renderOffset,
			.size = renderSize,
			.fillColor = style.blendColor,
			.uv1 = renderUV1,
			.uv2 = renderUV2,
			.cornerRadius = 0.0f,
			.colorBlendFactor = style.blendFactor,
			.alphaBlendFactor = style.blendFactor,
			.borderThickness = 0.0f,
			.texture = style.texture,
			});
	}
	void ImageRenderComponent::SetTransform(Vec2f offset, Vec2f size)
	{
		this->offset = offset;
		this->size = size;
		MarkDirty();
	} 
	void ImageRenderComponent::SetStyle(ImageStyle newStyle)
	{
		this->style = std::move(newStyle);
		MarkDirty();
	}
	void ImageRenderComponent::CalculateRenderLayout(Vec2f& renderOffset, Vec2f& renderSize, Vec2f& renderUV1, Vec2f& renderUV2) const
	{
		const Vec2f textureSize = static_cast<Vec2f>(style.texture == nullptr ? Vec2u(0, 0) : style.texture->GetSize());

		renderUV1 = style.uv1 * textureSize;
		renderUV2 = style.uv2 * textureSize;
		renderOffset = offset;
		renderSize = size;

		if (size.x <= 0.0f || size.y <= 0.0f || textureSize.x <= 0.0f || textureSize.y <= 0.0f)
			return;

		//renderUV1 and renderUV2 are already in pixels
		const Vec2f sourcePixelSize = renderUV2 - renderUV1;
		if (sourcePixelSize.x == 0.0f || sourcePixelSize.y == 0.0f)
			return;

		//Absolute values so that flipped UVs (uv1 > uv2) keep the correct aspect ratio
		const float sourceAspectRatio = std::abs(sourcePixelSize.x / sourcePixelSize.y);
		const float destinationAspectRatio = size.x / size.y;

		//Keeps the image's aspect ratio, using the full width of the node. Centered vertically
		auto MatchWidth = [&]()
			{
				renderSize.y = size.x / sourceAspectRatio;
				renderOffset.y += (size.y - renderSize.y) / 2.0f;
			};
		//Keeps the image's aspect ratio, using the full height of the node. Centered horizontally
		auto MatchHeight = [&]()
			{
				renderSize.x = size.y * sourceAspectRatio;
				renderOffset.x += (size.x - renderSize.x) / 2.0f;
			};

		switch (style.layout)
		{
		case ImageLayout::Fit:
			//The whole image is visible inside the node, the axis that would overflow is matched
			if (destinationAspectRatio > sourceAspectRatio)
				MatchHeight();
			else
				MatchWidth();
			break;
		case ImageLayout::Fill:
			//The node is completely covered, the part of the image that would overflow is cropped by adjusting the UVs
			if (destinationAspectRatio > sourceAspectRatio)
			{
				const float visibleHeight = sourcePixelSize.y * (sourceAspectRatio / destinationAspectRatio);
				renderUV1.y += (sourcePixelSize.y - visibleHeight) / 2.0f;
				renderUV2.y = renderUV1.y + visibleHeight;
			}
			else
			{
				const float visibleWidth = sourcePixelSize.x * (destinationAspectRatio / sourceAspectRatio);
				renderUV1.x += (sourcePixelSize.x - visibleWidth) / 2.0f;
				renderUV2.x = renderUV1.x + visibleWidth;
			}
			break;
		case ImageLayout::KeepWidth:
			MatchWidth();
			break;
		case ImageLayout::KeepHeight:
			MatchHeight();
			break;
		case ImageLayout::Stretch:
		default:
			break;
		}
	}
}