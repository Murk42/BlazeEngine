#pragma once
#include <BlazeEngine/Core/Time/ProgramTimePoint.h>

#include "BlazeEngine/Graphics/Renderers/Quad2DRenderer.h"
#include <BlazeEngine/UI/Text/TextLayoutMetadata.h>
#include <BlazeEngine/UI/Text/TextInputControl.h>

#include "BlazeEngine/UI/Graphics/RenderComponent.h"

namespace Blaze::UI
{
	class CursorRenderComponent : public RenderComponent
	{
	public:
		CursorRenderComponent(Node& node);
		~CursorRenderComponent() override = default;

		void Clear();
		void SetStyle(const TextStyle& style);
		void Setup(const Text::TextInputControl& inputControl, const Text::TextLayoutMetadata& layoutMetadata);
		void SetHideFlag(bool hide);

		void GetRenderPrimitives(IRenderPrimitiveList& renderPrimitiveList) override;
	private:
		ProgramTimePoint blinkingStart;
		uintMem prevCursorPos;

		Vec2f nodeRelativePos;
		Vec2f screenSize;
		ColorRGBAf color;
		ColorRGBAf selectionColor;

		struct SelectionBox
		{
			Vec2f pos1;
			Vec2f pos2;
		};
		Array<SelectionBox> selectionBoxes;

		bool hide : 1;

		void UpdateCursor(const Text::TextInputControl& inputControl, const Text::TextLayoutMetadata& layoutMetadata);
		void UpdateSelectionBoxes(const Text::TextInputControl& inputControl, const Text::TextLayoutMetadata& layoutMetadata);
	};
}
