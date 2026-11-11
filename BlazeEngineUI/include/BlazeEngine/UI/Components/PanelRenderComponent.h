#pragma once
#include "BlazeEngine/Graphics/Renderers/PanelRenderer.h"
#include "BlazeEngine/UI/Graphics/RenderComponent.h"

namespace Blaze::UI
{
	struct PanelStyle
	{
		ColorRGBAf fillColor = 0x111111ff_rgba;
		ColorRGBAf borderColor = 0xeeeeeeff_rgba;
		float borderThickness = 1;
		float cornerRadius = 5;
	};

	class BLAZE_API PanelRenderComponent : public RenderComponent
	{
	public:
		explicit PanelRenderComponent(Node& node);
		~PanelRenderComponent() override = default;

		void SetStyle(PanelStyle newStyle);
		inline const PanelStyle& GetStyle() const { return style; }

		void SetTransform(Vec2f offset, Vec2f size);

		void GetRenderPrimitives(IRenderPrimitiveList& renderPrimitiveList) override;
	private:
		Vec2f offset, size;
		PanelStyle style;
	};
}
