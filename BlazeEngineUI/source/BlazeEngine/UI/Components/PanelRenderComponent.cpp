#include "pch.h"
#include "BlazeEngine/UI/Components/PanelRenderComponent.h"

namespace Blaze::UI
{
	PanelRenderComponent::PanelRenderComponent(Node& node)
		: RenderComponent(node)
	{
	}
	void PanelRenderComponent::SetStyle(PanelStyle newStyle)
	{
		style = std::move(newStyle);
		MarkDirty();
	}
	void PanelRenderComponent::SetTransform(Vec2f offset, Vec2f size)
	{
		this->offset = offset;
		this->size = size;
		MarkDirty();
	}
	void PanelRenderComponent::GetRenderPrimitives(IRenderPrimitiveList& renderPrimitiveList)
	{
		renderPrimitiveList.Add(RenderPrimitive{
			   .offset = offset,
			   .size = size,
			   .fillColor = style.fillColor,
			   .borderColor = style.borderColor,
			   .uv1 = {},
			   .uv2 = {},
			   .cornerRadius = style.cornerRadius * node.GetFinalScale(),
			   .colorBlendFactor = 1.0f,
			   .alphaBlendFactor = 1.0f,
			   .borderThickness = style.borderThickness * node.GetFinalScale(),
			   .texture = nullptr,
			});
	}
}