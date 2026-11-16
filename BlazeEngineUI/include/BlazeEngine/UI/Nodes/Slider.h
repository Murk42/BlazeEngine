#pragma once
#include "BlazeEngine/UI/Components/PanelRenderComponent.h"
#include "BlazeEngine/UI/Components/ButtonComponent.h"
#include <functional>

namespace Blaze::UI::Nodes
{
	struct SliderStyle
	{
		ColorRGBAf highlightTint = { 0.0f, 0.0f, 0.0f, 0.4f };
		ColorRGBAf pressedTint = { 0.0f, 0.0f, 0.0f, 0.6f };

		PanelStyle handleStyle = {
			.fillColor = { 0.0f, 0.0f, 0.0f, 1.0f },
			.borderColor = { 0.9f, 0.9f, 0.9f, 1.0f },
			.borderThickness = 1,
			.cornerRadius = 0,
		};

		PanelStyle trackStyle = {
			.fillColor = { 0.0f, 0.0f, 0.0f, 0.2f },
			.borderColor = { 0.6f, 0.6f, 0.6f, 1.0f },
			.borderThickness = 1,
			.cornerRadius = 0,
		};
	};

	class BLAZE_API Slider : public Node
	{
	public:
		struct ValueChangedEvent
		{
			Slider& slider;
		};
		EventDispatcher<ValueChangedEvent> valueChangedEventDispatcher;

		explicit Slider(Node& parent, const NodeTransform& transform = { .size = { 200, 20 } }, float value = 0, Vec2f handleSize = { 30, 12 }, float trackThickness = 1.0f, const SliderStyle& style = {});
		~Slider() override;

		void SetStyle(const SliderStyle& newStyle);
		SliderStyle GetStyle() const;

		void SetValueChangedCallback(std::function<void(float value)> newValueChangedCallback);

		void SetValue(float newValue);
		void SetHandleSize(Vec2f newHandleSize);
		void SetTrackThickness(float thickness);

		inline float GetValue() const { return value; }
	private:
		InputComponent inputComponent{ *this };
		ButtonComponent buttonComponent{ inputComponent };
		//Render components are drawn in the order they are declared, the track must be drawn before the handle
		PanelRenderComponent trackRenderComponent{ *this };
		PanelRenderComponent handleRenderComponent{ *this };

		SliderStyle style;		

		float value;

		Vec2f handleSize;
		float trackThickness;

		float draggingMouseOffset;

		std::function<void(float value)> valueChangedCallback;

		Vec2f CalculateHandlePos() const;
		bool HitTestHandle(Vec2f mouseScreenPos, Vec2f* handleRelativePos = nullptr);

		void UpdateColor();

		void UpdateHandleRenderUnit();
		void UpdateTrackRenderUnit();

		void SetValueForHandleRelativePos(Vec2f handleRelativePos);

		void FinalTransformUpdated(Node& node);
		SIGNAL_SUBSCRIPTION(Slider, FinalTransformUpdated, Node::FinalTransformUpdated);

		void MouseButtonDown(const MouseButtonDownEvent& event);
		SIGNAL_SUBSCRIPTION(Slider, MouseButtonDown, inputComponent.MouseButtonDown);

		void MouseButtonUp(const MouseButtonUpEvent& event);
		SIGNAL_SUBSCRIPTION(Slider, MouseButtonUp, inputComponent.MouseButtonUp);

		void MouseHitStatusChanged(const MouseHitStatusChangedEvent& event);
		SIGNAL_SUBSCRIPTION(Slider, MouseHitStatusChanged, inputComponent.MouseHitStatusChanged);

		void MouseMotion(const MouseMotionEvent& event);
		SIGNAL_SUBSCRIPTION(Slider, MouseMotion, inputComponent.MouseMotion);
	};
}
