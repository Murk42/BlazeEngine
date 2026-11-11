#pragma once
#include "BlazeEngine/UI/Components/ImageRenderComponent.h"
#include "BlazeEngine/UI/Core/Node.h"

namespace Blaze::UI::Nodes
{
	class BLAZE_API Image : public Node
	{
	public:
		Image(Node& parent, const NodeTransform& transform = { }, ImageStyle style = {});
		~Image() override = default;

		void SetStyle(ImageStyle style);
		const ImageStyle& GetStyle() const;
	private:
		ImageRenderComponent imageRenderComponent{ *this };

		void FinalTransformUpdated(Node& node);
		SIGNAL_SUBSCRIPTION(Image, FinalTransformUpdated, Node::FinalTransformUpdated);
	};
}