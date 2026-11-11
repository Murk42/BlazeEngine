#include "pch.h"
#include "BlazeEngine/UI/Nodes/Slider.h"
#include "BlazeEngine/Runtime/IO/Input.h"

namespace Blaze::UI::Nodes
{
	Slider::Slider(Node& parent, const NodeTransform& transform, float value, Vec2f handleSize, float trackThickness, const SliderStyle& style)
		: Node(parent, transform), value(0.0f), handleSize(30, 12), trackThickness(1), draggingMouseOffset(0)
	{
		SetStyle(style);
		SetTrackThickness(trackThickness);
		SetHandleSize(handleSize);
		SetValue(value);
	}
	Slider::~Slider() = default;
	void Slider::SetStyle(const SliderStyle& newStyle)
	{
		style = newStyle;
			
		handleRenderComponent.SetStyle(newStyle.handleStyle);
		trackRenderComponent.SetStyle(newStyle.trackStyle);

		UpdateColor();
	}
	SliderStyle Slider::GetStyle() const
	{
		return style;
	}
	void Slider::SetValue(float newValue)
	{
		if (newValue < 0.0f)
			newValue = 0.0f;
		else if (newValue > 1.0f)
			newValue = 1.0f;

		if (value == newValue)
			return;

		this->value = newValue;
		UpdateHandleRenderUnit();

		if (valueChangedCallback)
			valueChangedCallback(newValue);
		valueChangedEventDispatcher.Call({ *this });
	}
	void Slider::SetHandleSize(Vec2f newHandleSize)
	{
		newHandleSize.x = std::max(newHandleSize.x, 1.0f);
		newHandleSize.y = std::max(newHandleSize.y, 1.0f);

		handleSize = newHandleSize;
		UpdateHandleRenderUnit();
	}
	void Slider::SetTrackThickness(float thickness)
	{
		thickness = std::max(thickness, 1.0f);

		trackThickness = thickness;
		UpdateTrackRenderUnit();
	}
	void Slider::SetValueChangedCallback(std::function<void(float)> newValueChangedCallback)
	{
		valueChangedCallback = std::move(newValueChangedCallback);
	}
	static float Mix(float a, float b, float t)
	{
		return b * t + a * (1 - t);
	}
	static ColorRGBAf Mix(ColorRGBAf a, ColorRGBAf b)
	{
		return { Mix(a.r, b.r, b.a), Mix(a.g, b.g, b.a), Mix(a.b, b.b, b.a), a.a };
	}
	Vec2f Slider::CalculateHandlePos() const
	{
		const auto& transform = GetTransform();

		float slideLength = transform.size.x - handleSize.x;
			
		Vec2f pos{
			slideLength > 0.0f ? slideLength * value : slideLength * 0.5f,
			(transform.size.y - handleSize.y) / 2
		};
		
		return pos;
	}
	void Slider::UpdateColor()
	{
		PanelStyle panelStyle = handleRenderComponent.GetStyle();
		if (buttonComponent.IsDown())
		{
			panelStyle.fillColor = Mix(style.handleStyle.fillColor, style.pressedTint);
			panelStyle.borderColor = Mix(style.handleStyle.borderColor, style.pressedTint);
		}
		else if (buttonComponent.IsMouseOver())
		{
			panelStyle.fillColor = Mix(style.handleStyle.fillColor, style.highlightTint);
			panelStyle.borderColor = Mix(style.handleStyle.borderColor, style.highlightTint);
		}
		else
		{
			panelStyle.fillColor = style.handleStyle.fillColor;
			panelStyle.borderColor = style.handleStyle.borderColor;
		}

		handleRenderComponent.SetStyle(std::move(panelStyle));
	}
	void Slider::UpdateHandleRenderUnit()
	{
		const auto& finalTransform = GetFinalTransform();

		Vec2f finalHandleSize = handleSize * GetFinalScale();

		handleRenderComponent.SetTransform(
			TransformFromLocalToFinalSpace(CalculateHandlePos()) - finalTransform.position, 
			finalHandleSize);
	}
	void Slider::UpdateTrackRenderUnit()
	{
		const auto& finalTransform = GetFinalTransform();

		trackRenderComponent.SetTransform(
			Vec2f(0, (finalTransform.size.y - trackThickness) / 2),
			Vec2(finalTransform.size.x, trackThickness * GetFinalScale())
			);
	}
	void Slider::SetValueForHandleRelativePos(Vec2f handleRelativePos)
	{
		const auto& transform = GetTransform();
		if (transform.size.x - handleSize.x > 0.0f)
			SetValue(value + (handleRelativePos.x - draggingMouseOffset) / (transform.size.x - handleSize.x));
	}
	bool Slider::HitTestHandle(Vec2f mouseScreenPos, Vec2f* handleRelativePosOut)
	{
		Vec2f handleRelativePos = TransformFromFinalToLocalSpace(mouseScreenPos) - CalculateHandlePos();

		if (handleRelativePosOut != nullptr)
			*handleRelativePosOut = handleRelativePos;

		return handleRelativePos.x >= 0 && handleRelativePos.y >= 0 && handleRelativePos.x < handleSize.x && handleRelativePos.y < handleSize.y;
	}
	void Slider::FinalTransformUpdated(Node& node)
	{
		UpdateHandleRenderUnit();
		UpdateTrackRenderUnit();
	}
	void Slider::MouseButtonDown(const MouseButtonDownEvent& event)
	{
		if (event.button == Input::MouseButton::Left)
		{
			UpdateColor();

			Vec2f handleRelativePos;
			if (HitTestHandle(event.pos, &handleRelativePos))
				draggingMouseOffset = handleRelativePos.x;
			else
			{
				draggingMouseOffset = handleSize.x / 2;
				SetValueForHandleRelativePos(handleRelativePos);
			}
		}
	}
	void Slider::MouseButtonUp(const MouseButtonUpEvent& event)
	{
		if (event.button == Input::MouseButton::Left)
		{
			UpdateColor();

			if (!buttonComponent.IsMouseOver())
				Input::SetCursorType(Input::CursorType::Default);
		}
	}
	void Slider::MouseHitStatusChanged(const MouseHitStatusChangedEvent& event)
	{		
		UpdateColor();

		if (buttonComponent.IsDown() || buttonComponent.IsMouseOver())
			Input::SetCursorType(Input::CursorType::ResizeEW);
		else
			Input::SetCursorType(Input::CursorType::Default);
	}
	void Slider::MouseMotion(const MouseMotionEvent& event)
	{
		if (buttonComponent.IsDown() && event.mouseID == inputComponent.GetCapturedMouseID())
		{
			Vec2f handleLocalPos = TransformFromFinalToLocalSpace(event.pos) - CalculateHandlePos();
			SetValueForHandleRelativePos(handleLocalPos);
		}
	}
}