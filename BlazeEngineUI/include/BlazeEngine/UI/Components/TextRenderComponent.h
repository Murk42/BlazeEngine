#pragma once
#include "BlazeEngine/UI/Graphics/Renderers/TextRendererBase.h"
#include <BlazeEngine/UI/Text/TextLayoutMetadata.h>

#include "BlazeEngine/UI/Graphics/RenderComponent.h"
#include "BlazeEngine/UI/Text/TextStyle.h"
	
namespace Blaze::UI
{
	class BLAZE_API TextRenderComponent : public RenderComponent
	{
	public:
		struct GlyphRenderData
		{
			Vec2f offset;
			Vec2f size;
			Vec2u16 uv1;
			Vec2u16 uv2;
		};

		TextRenderComponent(Node& node);
		~TextRenderComponent() override = default;
		
		void Clear();
		Vec2f Setup(const Text::TextLayoutMetadata& layoutMetadata, const TextStyle& style);
		void SetOffset(Vec2f offset);

		void GetRenderPrimitives(IRenderPrimitiveList& renderPrimitiveList) override;
	private:
		Vec2f offset;
		const Graphics::Texture2D* atlas;
		Array<GlyphRenderData> glyphs;
		ColorRGBAf color;
	};
}