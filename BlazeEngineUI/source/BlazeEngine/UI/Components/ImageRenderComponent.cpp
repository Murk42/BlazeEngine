#include "pch.h"
#include "BlazeEngine/UI/Components/ImageRenderComponent.h"

#include "BlazeEngine/Core/Common/Rect.h"
#include "BlazeEngine/Graphics/Core/OpenGL/OpenGLWrapper/Textures/OpenGLTexture2D.h"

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

		const Vec2f sourceUVSize = renderUV2 - renderUV1;
		const Vec2f sourcePixelSize = sourceUVSize * textureSize;
		if (sourcePixelSize.x <= 0.0f || sourcePixelSize.y <= 0.0f)
			return;

		const float sourceAspectRatio = sourcePixelSize.x / sourcePixelSize.y;
		const float destinationAspectRatio = size.x / size.y;

		switch (style.layout)
		{
		case ImageLayout::Fit: {
			if (destinationAspectRatio < sourceAspectRatio)
			{
				renderSize.x = size.y * sourceAspectRatio;
				renderOffset.x += (size.x - renderSize.x) / 2.0f;
			}
			else
			{
				renderSize.y = size.x / sourceAspectRatio;
				renderOffset.y += (size.y - renderSize.y) / 2.0f;
			}
			break;
		}
		case ImageLayout::Fill: {
			if (destinationAspectRatio < sourceAspectRatio)
			{
				const float visiblePixelWidth = sourcePixelSize.y * destinationAspectRatio;
				const float croppedUVWidth = visiblePixelWidth / textureSize.x;

				renderUV1.x += (sourceUVSize.x - croppedUVWidth) / 2.0f;
				renderUV2.x = renderUV1.x + croppedUVWidth;
			}
			else
			{
				const float visiblePixelHeight = sourcePixelSize.x / destinationAspectRatio;
				const float croppedUVHeight = visiblePixelHeight / textureSize.y;

				renderUV1.y += (sourceUVSize.y - croppedUVHeight) / 2.0f;
				renderUV2.y = renderUV1.y + croppedUVHeight;
			}
			break;
		}
		case ImageLayout::KeepWidth:
			{
				renderSize.y = size.x / sourceAspectRatio;
				renderOffset.y += (size.y - renderSize.y) / 2.0f;
				break;
			}
		case ImageLayout::KeepHeight:
			{
				renderSize.x = size.y * sourceAspectRatio;
				renderOffset.x += (size.x - renderSize.x) / 2.0f;
				break;
			}
		case ImageLayout::Stretch:
		default:
			break;
		}
	}
}