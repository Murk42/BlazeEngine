#pragma once
#include "BlazeEngine/Graphics/Core/Texture2D.h"
#include "BlazeEngine/Graphics/Renderers/TexturedRectRenderer.h"
#include "BlazeEngine/UI/Core/NodeFinalTransform.h"
#include "BlazeEngine/UI/Graphics/RenderComponent.h"

namespace Blaze::UI
{
	enum class ImageLayout
	{
		Fit,
		Stretch,
		Fill,
		KeepWidth,
		KeepHeight
	};

	struct ImageStyle
	{
		Graphics::Texture2D* texture;
		Vec2f uv1 = Vec2f(0), uv2 = Vec2f(1);
		ColorRGBAf blendColor = ColorRGBAf(1.0f, 1.0f, 1.0f, 1.0f);
		float blendFactor = 0.0f;
		ImageLayout layout = ImageLayout::Fit;
	};

	class BLAZE_API ImageRenderComponent : public RenderComponent
	{
	public:
		ImageRenderComponent(Node& node);
		ImageRenderComponent(Node& node, ImageStyle newStyle);
		~ImageRenderComponent() override = default;

		void GetRenderPrimitives(IRenderPrimitiveList& renderPrimitiveList) override;

		void SetTransform(Vec2f offset, Vec2f size);
		void SetStyle(ImageStyle newStyle);
		inline const ImageStyle& GetStyle() const { return style; }
	protected:
		Vec2f offset, size;
		ImageStyle style;

		void CalculateRenderLayout(Vec2f& renderOffset, Vec2f& renderSize, Vec2f& renderUV1, Vec2f& renderUV2) const;
	};
}
