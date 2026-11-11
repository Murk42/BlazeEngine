#include "pch.h"
#include "BlazeEngine/UI/Components/TextRenderComponent.h"
#include "BlazeEngine/UI/Text/FontAtlas.h"
#include "BlazeEngine/UI/Text/FontFace.h"
#include <freetype/freetype.h>

#include "BlazeEngine/UI/Core/Node.h"

namespace Blaze::UI
{
	TextRenderComponent::TextRenderComponent(Node& node)
		: RenderComponent(node), offset(0, 0), atlas(nullptr)
	{
	}	
	void TextRenderComponent::Clear()
	{
		atlas = nullptr;
		glyphs.Clear();
		MarkDirty();
	}
	Vec2f TextRenderComponent::Setup(const Text::TextLayoutMetadata& layoutMetadata, const TextStyle& style)
	{	
		glyphs.Clear();

		color = style.color;

		if (style.fontDataResolver == nullptr)
		{
			Clear();
			return { 0.0f, 0.0f };
		}

		TextFontData fontData = style.fontDataResolver->GetFontData(style.fontHeight);

		if (!fontData.Valid())
			return { 0.0f, 0.0f };

		atlas = fontData.atlas->GetTexture().Ptr();
	
		glyphs.Resize(layoutMetadata.GetGlyphCount());

		float maxWidth = 0.0f;		
		for (uintMem i = 0; i < glyphs.Count(); ++i)
		{
			GlyphRenderData& glyphRenderData = glyphs[i];
			Text::TextLayoutMetadata::GlyphLayoutData glyphLayoutData = layoutMetadata.GetGlyphData(i);
			Text::TextLayoutMetadata::CharacterLayoutData characterLayoutData = layoutMetadata.GetCharacterData(glyphLayoutData.characterIndex);
			Text::TextLayoutMetadata::LineLayoutData lineLayoutData = layoutMetadata.GetLineData(characterLayoutData.lineIndex);

			FT_Load_Glyph(static_cast<FT_Face>(fontData.fontFace->GetHandle()), static_cast<FT_UInt>(glyphLayoutData.glyphIndex), FT_LOAD_COMPUTE_METRICS | FT_LOAD_NO_BITMAP);

			glyphRenderData.offset = Math::Floor(lineLayoutData.lineStart + glyphLayoutData.offset);
			glyphRenderData.size = Math::Floor(glyphLayoutData.size);

			Vec2u16 uv1, uv2;
			if (fontData.atlas->GetGlyphUV(glyphLayoutData.glyphIndex, uv1, uv2))
			{
				glyphRenderData.uv1 = uv1;
				glyphRenderData.uv2 = uv2;
			}
			else
			{
				glyphRenderData.uv1 = Vec2u16();
				glyphRenderData.uv2 = Vec2u16();
				glyphRenderData.size = Vec2f();
			}

			maxWidth = std::max(maxWidth, lineLayoutData.width);
		}		

		MarkDirty();
		
		return Vec2f{ maxWidth, static_cast<float>(style.fontHeight) * static_cast<float>(layoutMetadata.GetLineCount()) };
	}
	void TextRenderComponent::SetOffset(Vec2f offset)
	{
		this->offset = offset;
	}
	void TextRenderComponent::GetRenderPrimitives(IRenderPrimitiveList& renderPrimitiveList)
	{
		for (const auto& glyph : glyphs)
		{
			renderPrimitiveList.Add(RenderPrimitive{
				.offset = glyph.offset + offset,
				.size = glyph.size,
				.fillColor = color,
				.borderColor = { },
				.uv1 = Vec2f(glyph.uv1),
				.uv2 = Vec2f(glyph.uv2),
				.cornerRadius = 0.0f,
				.colorBlendFactor = 1.0f,
				.alphaBlendFactor = 0.0f,
				.borderThickness = 0.0f,
				.texture = atlas,
				});
		}
	}
}
