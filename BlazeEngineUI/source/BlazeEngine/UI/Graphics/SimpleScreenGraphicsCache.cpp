#include "pch.h"
#include <BlazeEngine/UI/Graphics/SimpleScreenGraphicsCache.h>

#include "BlazeEngine/UI/Core/Screen.h"

namespace Blaze::UI
{
	SimpleScreenGraphicsCache::SimpleScreenGraphicsCache()
		: dirty(false)
	{
	}
	SimpleScreenGraphicsCache::~SimpleScreenGraphicsCache()
	{
	}
	void SimpleScreenGraphicsCache::MarkDirty()
	{
		dirty = true;
	}
	void SimpleScreenGraphicsCache::Order(ArrayView<UI::Node&> nodes)
	{
	}
	/*void SimpleScreenGraphicsCache::UpdateCache(Screen& screen, const Graphics::RendererRegistry& registry)
	{
		if (!dirty)
			return;

		dirty = false;

		renderGroups.Clear();
		renderQueue = GetRenderOrder(screen);

		if (renderQueue.Empty())
			return;

		Graphics::IRenderer* prevRenderer = nullptr;

		RenderGroup* group = nullptr;

		for (uintMem i = 0; i < renderQueue.Count(); ++i)
		{
			auto& renderItem = renderQueue[i];

			Graphics::IRenderer* renderer = renderItem.renderComponent.GetRenderer(registry);

			if (renderer == nullptr)
			{
				renderQueue.EraseAt(i);
				--i;

				continue;
			}

			if (prevRenderer == renderer)
				++group->renderItemCount;
			else
			{
				prevRenderer = renderer;
				group = &*renderGroups.AddBack(RenderGroup{.renderItemCount = 1, .renderer = *renderer });
			}
		}
	}*/
	auto SimpleScreenGraphicsCache::GetRenderGroups() const -> ArrayView<RenderGroup>
	{
		return renderGroups;
	}
	auto SimpleScreenGraphicsCache::GetRenderQueue() const -> ArrayView<RenderItem>
	{
		return renderQueue;
	}
	auto SimpleScreenGraphicsCache::GetRenderOrder(UI::Screen& screen) -> Array<RenderItem>
	{
		Array<RenderItem> arr;

		for (auto& node : screen.GetTree())
		{
			if (!node.IsEnabled())
				continue;

			for (auto& component : node.GetComponents())
			{
				if (auto* renderComponent = dynamic_cast<RenderComponent*>(&component))
				{
					arr.AddBack(RenderItem{ .renderComponent = *renderComponent });
				}
			}
		}

		return arr;
	}
}
