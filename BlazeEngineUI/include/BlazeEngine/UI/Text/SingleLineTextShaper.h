#pragma once
#include <BlazeEngine/UI/Text/TextShaper.h>
#include "BlazeEngine/UI/Text/TextStyle.h"

namespace Blaze::UI::Text
{
	class SingleLineTextShaper : public TextShaper
	{
	public:
		SingleLineTextShaper(u8StringView textContext, const TextStyle& textStyle);
		~SingleLineTextShaper() override;

		virtual Array<ShapedString> Shape(u8StringView text) const override;
		ShapedString ShapeSingleLine(u8StringView text) const;

		inline u8StringView GetTextContext() const { return textContext; }
		inline const TextStyle& GetTextStyle() const { return textStyle; }
	private:
		const u8StringView textContext;
		const TextStyle& textStyle;
		FontSizeHandle fontSize; //keeps fontHandle alive
		void* fontHandle;
	};
}