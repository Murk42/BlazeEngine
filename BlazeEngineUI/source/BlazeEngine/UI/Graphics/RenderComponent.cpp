#include "pch.h"
#include "BlazeEngine/UI/Graphics/RenderComponent.h"

#include "BlazeEngine/UI/Core/Engine.h"
#include "BlazeEngine/UI/Graphics/IGraphicsSystem.h"

namespace Blaze::UI
{
	RenderComponent::RenderComponent(Node& node)
		: Component(node), data(nullptr)
	{
		node.GetScreen().GetEngine().GetGraphicsSystem().ComponentAdded(*this);
	}

	RenderComponent::~RenderComponent()
	{
		node.GetScreen().GetEngine().GetGraphicsSystem().ComponentRemoved(*this);
	}

	void RenderComponent::MarkDirty()
	{
		node.GetScreen().GetEngine().GetGraphicsSystem().ComponentDirty(*this);
	}
	void RenderComponent::SetClipRect(const NodeClipRect& newClipRect)
	{
		if (clipRect == newClipRect)
			return;

		clipRect = newClipRect;
		MarkDirty();
	}
}
