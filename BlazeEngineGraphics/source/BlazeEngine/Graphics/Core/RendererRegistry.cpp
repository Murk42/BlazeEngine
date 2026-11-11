#include "pch.h"
#include "BlazeEngine/Graphics/Core/RendererRegistry.h"

namespace Blaze::Graphics
{
	RendererRegistry::RendererRegistry(ArrayView<IRenderer&> renderers)
		: RendererRegistry()
	{
		for (auto& renderer : renderers)
			RegisterRenderer(renderer);
	}
	void RendererRegistry::RegisterRenderer(IRenderer& renderer, StringView name)
	{
		Key key{ renderer.GetTypeID(), name };
		auto it = renderers.Find(key);

		if (!it.IsNull())
			renderers.Erase(it);

		renderers.Insert(key, renderer);
	}
	IRenderer* RendererRegistry::GetRenderer(uint64 type, const StringView& name) const
	{
		Key key{ type, name };
		auto it = renderers.Find(key);

		if (!it.IsNull())
			return &it->value;
		else
			return nullptr;
	}
	uint64 RendererRegistry::Key::Hash() const
	{
		return name.Hash() ^ Blaze::Hash<uint64>().Compute(type);
	}
}