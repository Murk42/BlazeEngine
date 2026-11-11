#include "pch.h"
#include <BlazeEngine/Core/Common/Rect.h>
#include "BlazeEngine/Core/Container/Map.h"
#include <BlazeEngine/UI/Graphics/OptimalScreenGraphicsCache.h>
#include "BlazeEngine/UI/Core/Screen.h"

namespace Blaze::UI
{
	struct OptimalScreenGraphicsCache::UINodeCache
	{
		UI::Node& node;
		Rectf boundingRect;
	};
	struct OptimalScreenGraphicsCache::Node
	{
		Array<UINodeCache> uiNodes;
		Array<Node*> children;
	};
	struct OptimalScreenGraphicsCache::NodeRenderPreGroup
	{
		Map<String, Array<RenderItem>> subGroups;
	};

	bool RectIntersect(Rectf r1, Rectf r2)
	{
		return r1.x + r1.w > r2.x && r1.x < r2.x + r2.w &&
			r1.y + r1.h > r2.y && r1.y < r2.y + r2.h;
	}


    OptimalScreenGraphicsCache::OptimalScreenGraphicsCache()
        : dirty(true)
    {
    }
    OptimalScreenGraphicsCache::~OptimalScreenGraphicsCache()
    {
    }
    void OptimalScreenGraphicsCache::MarkDirty()
    {
        dirty = true;
    }
    void OptimalScreenGraphicsCache::Order(ArrayView<UI::Node&> nodes)
    {
        if (!dirty)
            return;

        dirty = false;

		renderGroups.Clear();
		Array<Node> renderOrder;
		for (auto& node : nodes)
			AddNodes(node, renderOrder);

		PromoteNodes(renderOrder);

		auto preGroups = CreatePreGroups(renderOrder);

		CombinePreGroups(preGroups);

		CreateGroupsAndQueue(preGroups, renderGroups, renderQueue);
    }
    auto OptimalScreenGraphicsCache::GetRenderGroups() const -> ArrayView<RenderGroup>
    {
		return renderGroups;
    }
    auto OptimalScreenGraphicsCache::GetRenderQueue() const -> ArrayView<RenderItem>
    {
		return renderQueue;
    }
	bool OptimalScreenGraphicsCache::DoIntersect(Node* n1, Node* n2)
	{
		auto& uiNodes1 = n1->uiNodes;
		auto& uiNodes2 = n2->uiNodes;

		for (uintMem i = 0; i < uiNodes1.Count(); ++i)
			for (uintMem j = 0; j < uiNodes2.Count(); ++j)
				if (RectIntersect(uiNodes1[i].boundingRect, uiNodes2[j].boundingRect))
					return true;

		return false;
	}
	void OptimalScreenGraphicsCache::AddNode(UI::Node& node, Array<Node>& arr)
	{
		const auto& finalTransform = node.GetFinalTransform();
		Vec2f pos = finalTransform.position;
		Vec2f size = finalTransform.size;
		float rot = finalTransform.rotation;
		float cos = Math::Cos(rot);
		float sin = Math::Sin(rot);
		Vec2f p1 = pos;
		Vec2f p2 = pos + Vec2f(cos, sin) * size.x;
		Vec2f p3 = pos + Vec2f(-sin, cos) * size.y;
		Vec2f p4 = p2 + p3 - p1;
		Vec2f pMax = Vec2f(std::max({ p1.x, p2.x, p3.x, p4.x }), std::max({ p1.y, p2.y, p3.y, p4.y }));
		Vec2f pMin = Vec2f(std::min({ p1.x, p2.x, p3.x, p4.x }), std::min({ p1.y, p2.y, p3.y, p4.y }));

		arr.AddBack(Node{
			.uiNodes = Array<UINodeCache>({ UINodeCache{.node = node, .boundingRect = Rectf(pMin, pMax - pMin) } }),
			.children = Array<Node*>(),
			});
	}
	void OptimalScreenGraphicsCache::AddNodesRecursive(UI::Node& node, Array<Node>& arr)
	{
		if (!node.IsEnabled())
			return;

		AddNode(node, arr);

		for (auto& child : node.GetChildren())
			AddNodesRecursive(child, arr);
	}
	void OptimalScreenGraphicsCache::AddNodes(UI::Node& root, Array<Node>& nodes)
	{
		AddNode(root, nodes);

		for (auto& child : root.GetChildren())
			AddNodesRecursive(child, nodes);
	}

	void OptimalScreenGraphicsCache::PromoteNodes(Array<Node>& arr)
	{
		if (arr.Count() == 0)
			return;

		for (uintMem i = 1; i < arr.Count(); ++i)
			arr[i - 1].children.AddBack(&arr[i]);

		for (uintMem i = 1; i < arr.Count() - 1; ++i)
		{
			Node& node1 = arr[i];
			auto node2It = arr.FirstIterator() + i - static_cast<uintMem>(1);

			//if (node1.uiNodes.Empty())
			//	break;

			//I dont understand why this is here
			if (DoIntersect(&node1, node2It.Ptr()))
				continue;

			//j overflows to UINT_MAX
			for (; node2It != arr.AheadIterator(); --node2It)
			{
				Node& node2 = *node2It;

				//if (node2.uiNodes.Empty())
				//	continue;

				if (DoIntersect(&node1, &node2))
				{
					bool combined = false;
					for (uintMem k = 0; k < node2.children.Count(); ++k)
					{
						Node* child = node2.children[k];
						if (!DoIntersect(&node1, child))
						{
							child->children.Append(std::move(node1.children));
							child->uiNodes.Append(std::move(node1.uiNodes));

							for (uintMem l = 0; l < arr[i + 1].children.Count(); ++l)
								if (arr[i + 1].children[l] == &arr[i])
									arr[i + 1].children.EraseAt(l);

							combined = true;
							break;
						}
					}

					if (!combined)
						node2.children.AddBack(&node1);

					break;
				}
			}
		}

		//for (auto it = arr.LastIterator(); it != arr.AheadIterator(); --it)
		//{
		//	for (auto it2 = it - 1; it2 != arr.AheadIterator(); --it2)
		//		if (DoIntersect(&*it, &*it2))
		//		if (RectIntersect(it2->uiNodes[0].boundingRect, it->uiNodes[0].boundingRect))
		//		{
		//			it2->children.AddBack(&*it);
		//			break;
		//		}
		//}
	}
	Array<OptimalScreenGraphicsCache::NodeRenderPreGroup> OptimalScreenGraphicsCache::CreatePreGroups(const Array<Node>& renderOrder)
	{
		Array<NodeRenderPreGroup> preGroups;
		preGroups.ReserveExactly(renderOrder.Count());

		Set<RenderComponent*> usedRenderUnits;

		for (auto& el : renderOrder)
		{
			if (el.uiNodes.Count() == 0)
				continue;

			for (auto& node : el.uiNodes)
			{
				for (auto& component : node.node.GetComponents())
				{
					if (auto* renderComponent = dynamic_cast<RenderComponent*>(&component))
					{
						if (usedRenderUnits.Find(renderComponent).IsNull())
						{
							auto& preGroup = *preGroups.AddBack();
							usedRenderUnits.Insert(renderComponent);
							//auto renderer = renderComponent->GetRenderer(registry);
							//if (renderer != nullptr)
							//{
								auto& nodes = preGroup.subGroups.Insert(renderComponent->GetShaderName()).iterator->value;
								nodes.AddBack(RenderItem{ *renderComponent });
							//}
						}
					}
				}
			}
		}

		return preGroups;
	}
	void OptimalScreenGraphicsCache::CombinePreGroups(Array<NodeRenderPreGroup>& preGroups)
	{
		if (preGroups.Count() == 0)
			return;

		for (uintMem i = 0; i < preGroups.Count() - 1; ++i)
		{
			for (auto& pair : preGroups[i].subGroups)
			{
				auto it = preGroups[i + 1].subGroups.Find(pair.key);
				if (!it.IsNull())
				{
					pair.value.Append(std::move(it->value));

					preGroups[i + 1].subGroups.Erase(it);

					if (preGroups[i + 1].subGroups.Count() == 0)
						preGroups.EraseAt(i + 1);

					break;
				}
			}
		}
	}
	void OptimalScreenGraphicsCache::CreateGroupsAndQueue(const Array<NodeRenderPreGroup>& preGroups, Array<RenderGroup>& renderGroups, Array<RenderItem>& queue)
	{
		queue.Clear();
		renderGroups.ReserveExactly(preGroups.Count());

		for (auto& preGroup : preGroups)
		{
			for (auto& [renderer, group] : preGroup.subGroups)
			{
				auto& renderGroup = *renderGroups.AddBack(RenderGroup{ group.Count() });
				queue.Append(std::move(group));
			}
		}
	}
}
