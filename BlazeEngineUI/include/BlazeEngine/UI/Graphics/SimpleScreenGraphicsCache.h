#pragma once
#include <BlazeEngine/UI/Graphics/IScreenGraphicsCache.h>

#include "BlazeEngine/UI/Core/Node.h"

namespace Blaze::UI
{
	class SimpleScreenGraphicsCache : public IScreenGraphicsCache
	{
	public:
		SimpleScreenGraphicsCache();
		~SimpleScreenGraphicsCache();

		void MarkDirty() override;

		void Order(ArrayView<UI::Node&> nodes) override;

		ArrayView<RenderGroup> GetRenderGroups() const override;
		ArrayView<RenderItem> GetRenderQueue() const override;
	private:
		bool dirty;
		Array<RenderGroup> renderGroups;
		Array<RenderItem> renderQueue;

		Array<RenderItem> GetRenderOrder(UI::Screen& screen);
	};
}
