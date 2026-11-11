#pragma once
#include "BlazeEngine/Core/BlazeEngineCoreDefines.h"
#include "BlazeEngine/Core/Type/TypeTraits.h"
#include "BlazeEngine/Core/Container/Map.h"
#include "BlazeEngine/Core/Container/ArrayView.h"
#include "BlazeEngine/Graphics/Core/IRenderer.h"

namespace Blaze::Graphics
{
	class RendererRegistry
	{
	public:
		struct Key
		{
			uint64 type;
			String name;

			uint64 Hash() const;

			bool operator==(const Key& other) const = default;
			bool operator!=(const Key& other) const = default;
		};

		RendererRegistry() = default;
		RendererRegistry(const RendererRegistry& other) = default;
		RendererRegistry(RendererRegistry&& other) noexcept = default;
		RendererRegistry(ArrayView<IRenderer&> renderers);
		template<IsDerivedFrom<IRenderer> ... R>
		RendererRegistry(R& ... renderers);

		template<IsDerivedFrom<IRenderer> T>
		void RegisterRenderer(T& renderer, StringView name = { });
		void RegisterRenderer(IRenderer& renderer, StringView name = { });

		template<IsDerivedFrom<IRenderer> T>
		T* GetRenderer(const StringView& name) const;
		template<IsDerivedFrom<IRenderer> T>
		T* GetRenderer() const;
		IRenderer* GetRenderer(uint64 type, const StringView& name) const;

		inline const Map<Key, IRenderer&>& GetRenderers() const { return renderers; }

		RendererRegistry& operator=(const RendererRegistry& other) = default;
		RendererRegistry& operator=(RendererRegistry&& other) noexcept = default;
	private:
		Map<Key, IRenderer&> renderers;
	};

	template<IsDerivedFrom<IRenderer> ... R>
	inline RendererRegistry::RendererRegistry(R& ... renderers)
		: RendererRegistry()
	{
		(RegisterRenderer(renderers), ...);
	}
	template<IsDerivedFrom<IRenderer> T>
	inline void RendererRegistry::RegisterRenderer(T& renderer, StringView name)
	{
		RegisterRenderer(static_cast<IRenderer&>(renderer), name);
	}
	template<IsDerivedFrom<IRenderer> T>
	inline T* RendererRegistry::GetRenderer(const StringView& name) const
	{
		return dynamic_cast<T*>(GetRenderer(Blaze::GetTypeID<T>(), name));
	}
	template<IsDerivedFrom<IRenderer> T>
	inline T* RendererRegistry::GetRenderer() const
	{
		return dynamic_cast<T*>(GetRenderer(Blaze::GetTypeID<T>(), {}));
	}
}