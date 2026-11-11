#pragma once
#include <BlazeEngine/Core/Math/Vector.h>
#include <BlazeEngine/Core/Container/Array.h>
#include <BlazeEngine/Core/Container/ArrayView.h>
#include <BlazeEngine/UI/Text/TextShaper.h>
#include <BlazeEngine/UI/Text/TextStyle.h>

namespace Blaze::UI::Text
{
	class TextLayoutMetadata
	{
	public:
		struct LineLayoutData
		{
			uintMem firstCharacter;
			Vec2f lineStart;
			float width;
		};
		struct CharacterLayoutData
		{
			uintMem lineIndex;
			Vec2f cursorPos;			
		};
		struct GlyphLayoutData
		{
			uintMem characterIndex;
			uint32 glyphIndex;
			Vec2f offset;
			Vec2f size;
		};

		TextLayoutMetadata() = default;
		TextLayoutMetadata(const TextLayoutMetadata& other) = default;
		TextLayoutMetadata(TextLayoutMetadata&& other) noexcept = default;
		TextLayoutMetadata(const TextShaper& textShaper, u8StringView text, const TextStyle& style);
		TextLayoutMetadata(ArrayView<ShapedString> shapedLines, const TextStyle& style);
		~TextLayoutMetadata() = default;

		void Clear();

		void Setup(const TextShaper& textShaper, u8StringView text, const TextStyle& style);
		void Setup(ArrayView<ShapedString> shapedLines, const TextStyle& style);

		/*
			\param pos     position in text space
			\returns       Index to the hit character
		*/
		uintMem HitTestCharacters(Vec2f pos) const;
		/*
			\param pos     position in text space
			\param line    line whose characters to hit test
			\returns       Index to the hit character
		*/
		uintMem HitTestLineCharacters(Vec2f pos, uintMem line) const;		

		LineLayoutData GetLineData(uintMem lineIndex) const;
		CharacterLayoutData GetCharacterData(uintMem characterIndex) const;
		GlyphLayoutData GetGlyphData(uintMem glyphIndex) const;

		Vec2f GetCursorPosBeforeCharacter(uintMem characterIndex) const;
		Vec2f GetCursorPosAfterCharacter(uintMem characterIndex) const;

		inline uintMem GetLineCount() const { return lineData.Count(); }
		inline uintMem GetGlyphCount() const { return glyphData.Count(); }

		TextLayoutMetadata& operator=(const TextLayoutMetadata& other) = default;
		TextLayoutMetadata& operator=(TextLayoutMetadata&& other) noexcept = default;
	private:
		Array<GlyphLayoutData> glyphData;
		Array<CharacterLayoutData> characterData;
		Array<LineLayoutData> lineData;

		void UpdateLineLayout(ArrayView<ShapedString> shapedLines, const TextStyle& style);
		void UpdateCharacterLayout(ArrayView<ShapedString> shapedLines, const TextStyle& style);
		void UpdateGlyphLayout(ArrayView<ShapedString> shapedLines, const TextStyle& style);
	};
}