#pragma once
#include "BlazeEngine/Core/Common/Handle.h"
#include "BlazeEngine/UI/Core/Signal.h"
#include "BlazeEngine/UI/Core/StyleID.h"

namespace Blaze::UI
{
	template<typename T>
	concept StyleType = std::copy_constructible<T> && std::assignable_from<T&, const T&>;

	class StyleManager
	{
	public:
		void CleanStyles();

		template<StyleType T>
		void AddStyle(StyleID id, const T& style);
		template<StyleType T>
		void SetDefaultStyle(const T& style);
		template<StyleType T>
		T GetStyle(StyleID id) const;

		template<StyleType T>
		bool IsStyleDirty(StyleID id) const;
		bool IsAnyStyleDirty() const { return anyStyleDirty; }
	private:
		class IStylesContainer
		{
		public:
			virtual ~IStylesContainer() = default;

			virtual void CleanStyles() = 0;
		};

		template<StyleType T>
		class StylesContainer : public IStylesContainer
		{
		public:
			void CleanStyles() override;

			void AddStyle(StyleID styleID, const T& style);
			void SetDefaultStyle(const T& style);
			const T& GetStyle(StyleID styleID) const;

			bool IsStyleDirty(StyleID id) const;
		private:
			Map<StyleID, T> styles;
			T defaultStyle;

			Set<StyleID> dirtyStyleIDs;
			bool dirtyDefaultStyle = false;
		};

		bool anyStyleDirty = false;
		Array<Handle<IStylesContainer>> styleData;

		template<StyleType T>
		StylesContainer<T>* GetStyleContainer() const;
	};
	template<StyleType T>
	inline void StyleManager::StylesContainer<T>::CleanStyles()
	{
		dirtyStyleIDs.Clear();
		dirtyDefaultStyle = false;
	}
	template<StyleType T>
	inline void StyleManager::StylesContainer<T>::AddStyle(StyleID styleID, const T& style)
	{
		auto [it, inserted] = styles.Insert(styleID, style);

		if (!inserted)
			it->value = style;

		dirtyStyleIDs.Insert(styleID);
	}
	template<StyleType T>
	inline void StyleManager::StylesContainer<T>::SetDefaultStyle(const T& style)
	{
		defaultStyle = style;
		dirtyDefaultStyle = true;
	}
	template<StyleType T>
	inline const T& StyleManager::StylesContainer<T>::GetStyle(StyleID styleID) const
	{
		auto it = styles.Find(styleID);

		if (it.IsNull())
			return defaultStyle;

		return it->value;
	}
	template<StyleType T>
	inline bool StyleManager::StylesContainer<T>::IsStyleDirty(StyleID id) const
	{
		if (dirtyStyleIDs.Contains(id))
			return true;

		if (styles.Contains(id))
			return false;

		return dirtyDefaultStyle;
	}
	template<StyleType T>
	inline void StyleManager::AddStyle(StyleID id, const T& style)
	{
		StylesContainer<T>* container = GetStyleContainer<T>();

		if (container == nullptr)
		{
			auto handle = Handle<StylesContainer<T>>::Create();
			container = static_cast<StylesContainer<T>*>(handle.Ptr());
			styleData.AddBack(std::move(handle));
		}

		container->AddStyle(id, style);
		anyStyleDirty = true;
	}
	template<StyleType T>
	inline void StyleManager::SetDefaultStyle(const T& style)
	{
		StylesContainer<T>* container = GetStyleContainer<T>();

		if (container == nullptr)
		{
			auto handle = Handle<StylesContainer<T>>::Create();
			container = static_cast<StylesContainer<T>*>(handle.Ptr());
			styleData.AddBack(std::move(handle));
		}

		container->SetDefaultStyle(style);
		anyStyleDirty = true;
	}
	template<StyleType T>
	inline T StyleManager::GetStyle(StyleID id) const
	{
		StylesContainer<T>* container = GetStyleContainer<T>();

		if (container == nullptr)
			return { };

		return container->GetStyle(id);
	}
	template<StyleType T>
	inline bool StyleManager::IsStyleDirty(StyleID id) const
	{
		if (id == StyleID())
			return false;

		StylesContainer<T>* container = GetStyleContainer<T>();

		if (container == nullptr)
			return false;

		return container->IsStyleDirty(id);
	}
	template<StyleType T>
	inline auto StyleManager::GetStyleContainer() const -> StylesContainer<T>*
	{
		using Container = StylesContainer<T>;
		for (auto& data : styleData)
			if (Container* ptr = dynamic_cast<Container*>(&*data))
				return ptr;

		return nullptr;
	}
}
