#include "pch.h"
#include <BlazeEngine/UI/Components/CursorRenderComponent.h>
#include "BlazeEngine/Core/Time/TimeInterval.h"

namespace Blaze::UI
{
	CursorRenderComponent::CursorRenderComponent(Node& node)
		: RenderComponent(node), prevCursorPos(SIZE_MAX), nodeRelativePos({ 0, 0 }), screenSize({ 0, 0 }), hide(false)
	{
	}
	void CursorRenderComponent::Clear()
	{
		this->screenSize = { 0, 0 };
		MarkDirty();
	}
	void CursorRenderComponent::SetStyle(const TextStyle& style)
	{
		screenSize = style.cursorRelativeSize * style.fontHeight;

		color = style.cursorColor;
		selectionColor = style.selectionColor;

		MarkDirty();
	}
	void CursorRenderComponent::Setup(const Text::TextInputControl& inputControl, const Text::TextLayoutMetadata& layoutMetadata)
	{
		UpdateCursor(inputControl, layoutMetadata);
		UpdateSelectionBoxes(inputControl, layoutMetadata);

		MarkDirty();
	}
	void CursorRenderComponent::SetHideFlag(bool hide)
	{
		this->hide = hide;

		if (!hide)
			blinkingStart = { };

		MarkDirty();
	}
	void CursorRenderComponent::GetRenderPrimitives(IRenderPrimitiveList& renderPrimitiveList)
	{
		if (hide)
			return;

		const NodeFinalTransform& finalTransform = node.GetFinalTransform();
		Vec2f pos = nodeRelativePos + finalTransform.position;

		if (std::fmod((ProgramTimePoint() - blinkingStart).GetSeconds(), 1.0) < 0.5)
		{
			renderPrimitiveList.Add(RenderPrimitive{
				.offset = nodeRelativePos,
				.size = screenSize,
				.fillColor = color,
				.borderColor = { },
				.uv1 = { },
				.uv2 = { },
				.cornerRadius = 0.0f,
			    .colorBlendFactor = 1.0f,
			    .alphaBlendFactor = 1.0f,
				.borderThickness = 0.0f,
				.texture = nullptr,
				});
		}

		for (auto& box : selectionBoxes)
			renderPrimitiveList.Add(RenderPrimitive{
				.offset = box.pos1,
				.size = box.pos2 - box.pos1,
				.fillColor = selectionColor,
				.borderColor = { },
				.uv1 = { },
				.uv2 = { },
				.cornerRadius = 0.0f,
				.colorBlendFactor = 1.0f,
				.alphaBlendFactor = 1.0f,
				.borderThickness = 0.0f,
				.texture = nullptr,
				});
	}
	void CursorRenderComponent::UpdateCursor(const Text::TextInputControl& inputControl, const Text::TextLayoutMetadata& layoutMetadata)
	{
		uintMem cursorPos = inputControl.GetCursorPos();

		if (cursorPos != prevCursorPos)
		{
			blinkingStart = { };
			prevCursorPos = cursorPos;
		}

		nodeRelativePos = layoutMetadata.GetCursorPosBeforeCharacter(cursorPos);
		nodeRelativePos = Math::Floor(nodeRelativePos - Vec2f(screenSize.x / 2, 0));
	}
	void CursorRenderComponent::UpdateSelectionBoxes(const Text::TextInputControl& inputControl, const Text::TextLayoutMetadata& layoutMetadata)
	{
		uintMem selectionBegin = inputControl.GetSelectionBeginning();
		uintMem selectionEnd = inputControl.GetSelectionEnd();

		selectionBoxes.Clear();		

		if (selectionBegin == selectionEnd)
			return;

		uintMem beginLineIndex = layoutMetadata.GetCharacterData(selectionBegin).lineIndex;
		uintMem endLineIndex = layoutMetadata.GetCharacterData(selectionEnd - 1).lineIndex;

		Vec2f offset = Vec2f(0, -0.125f * screenSize.y);
		Vec2f size = Vec2f(0, 1.25f * screenSize.y);
		
		if (beginLineIndex == endLineIndex)
			selectionBoxes.AddBack(SelectionBox{ 
				.pos1 = offset + layoutMetadata.GetCursorPosBeforeCharacter(selectionBegin),
				.pos2 = offset + layoutMetadata.GetCursorPosAfterCharacter(selectionEnd - 1) + size
				});
		else
		{
			selectionBoxes.AddBack(SelectionBox{
				.pos1 = offset + layoutMetadata.GetCursorPosBeforeCharacter(selectionBegin),
				.pos2 = offset + layoutMetadata.GetCursorPosAfterCharacter(layoutMetadata.GetLineData(beginLineIndex + 1).firstCharacter -1) + size
				});

			for (uintMem i = beginLineIndex + 1; i < endLineIndex; ++i)
				selectionBoxes.AddBack(SelectionBox{
				.pos1 = offset + layoutMetadata.GetCursorPosBeforeCharacter(layoutMetadata.GetLineData(i).firstCharacter),
				.pos2 = offset + layoutMetadata.GetCursorPosAfterCharacter(layoutMetadata.GetLineData(i + 1).firstCharacter - 1) + size
					});

			selectionBoxes.AddBack(SelectionBox{
				.pos1 = offset + layoutMetadata.GetCursorPosBeforeCharacter(layoutMetadata.GetLineData(endLineIndex).firstCharacter),
				.pos2 = offset + layoutMetadata.GetCursorPosAfterCharacter(selectionEnd - 1) + size
				});
		}
	}
}