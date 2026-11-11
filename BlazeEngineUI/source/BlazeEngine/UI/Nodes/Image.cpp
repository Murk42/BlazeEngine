#include "pch.h"
#include "BlazeEngine/UI/Nodes/Image.h"

namespace Blaze::UI::Nodes
{
	Image::Image(Node& parent, const NodeTransform& transform, ImageStyle style)
		: Node(parent, transform), imageRenderComponent(*this, std::move(style))
	{
	}
	void Image::SetStyle(ImageStyle style)
	{
		imageRenderComponent.SetStyle(std::move(style));
	}
	const ImageStyle& Image::GetStyle() const
	{		
		return imageRenderComponent.GetStyle();
	}
	void Image::FinalTransformUpdated(Node& node)
	{
		imageRenderComponent.SetTransform({}, node.GetFinalTransform().size);
	}
}