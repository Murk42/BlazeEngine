#pragma once
#include "BlazeEngine/Runtime/IO/InputTypes.h"
#include "BlazeEngine/UI/Core/Component.h"
#include "BlazeEngine/UI/Core/Signal.h"

namespace Blaze::UI
{
	class IInputSystem;

	struct MouseButtonDownEvent;
	struct MouseButtonUpEvent;
	struct MouseMotionEvent;
	struct MouseHitStatusChangedEvent;
	struct MouseScrollEvent;
	struct KeyDownEvent;
	struct KeyUpEvent;
	struct TextInputEvent;
	struct SelectedEvent;
	struct DeselectedEvent;

	class BLAZE_API InputComponent : public Component
	{
	public:

		Signaler<MouseButtonDownEvent> MouseButtonDown;
		Signaler<MouseButtonUpEvent> MouseButtonUp;
		Signaler<MouseMotionEvent> MouseMotion;
		Signaler<MouseHitStatusChangedEvent> MouseHitStatusChanged;
		Signaler<MouseScrollEvent> MouseScroll;
		Signaler<KeyDownEvent> KeyDown;
		Signaler<KeyUpEvent> KeyUp;
		Signaler<TextInputEvent> TextInput;
		Signaler<SelectedEvent> Selected;
		Signaler<DeselectedEvent> Deselected;

		explicit InputComponent(Node& node);
		~InputComponent() override;

		void SetSelectableFlag(bool newSelectable);
		inline bool IsSelectable() const { return selectable; }

		bool IsSelected() const;
		bool Deselect();

		bool CaptureMouse(Input::MouseID mouseID);
		Input::MouseID GetCapturedMouseID() const;
		bool FreeMouse();
	private:

		IInputSystem* activeInputSystem;
		bool selectable : 1;

		friend class IInputSystem;
	};

	struct MouseButtonDownEvent : Signal<MouseButtonDownEvent>
	{
		IInputSystem& inputSubSystem;
		Input::MouseID mouseID;
		Input::MouseButton button;
		uint combo; //number of consecutive clicks
		Vec2f pos; //position in node coordinates
	};
	struct MouseButtonUpEvent : Signal<MouseButtonUpEvent>
	{
		IInputSystem& inputSubSystem;
		Input::MouseID mouseID;
		Input::MouseButton button;
		uint combo; //number of consecutive clicks
		Vec2f pos; //position in node coordinates
	};
	struct MouseMotionEvent : Signal<MouseMotionEvent>
	{
		IInputSystem & inputSubSystem;
		Input::MouseID mouseID;
		Vec2f delta;
		Vec2f pos; //position in window coordinates
	};
	struct MouseHitStatusChangedEvent : Signal<MouseHitStatusChangedEvent>
	{
		IInputSystem & inputSubSystem;
		Node::HitStatus oldHitStatus;
		Node::HitStatus newHitStatus;
		Vec2f pos;
	};
	struct MouseScrollEvent : Signal<MouseScrollEvent>
	{
		IInputSystem & inputSubSystem;
		Vec2f amount;
		Input::ScrollDirection direction;
		Vec2f pos; //position in window coordinates
	};
	struct KeyDownEvent : Signal<KeyDownEvent>
	{
		IInputSystem& inputSubSystem;
		Input::KeyboardID keyboardID;
		Input::Key key;
		Input::KeyModifier modifier;
		Input::KeyCode keyCode;
		bool repeat;
	};
	struct KeyUpEvent : Signal<KeyUpEvent>
	{
		IInputSystem & inputSubSystem;
		Input::KeyboardID keyboardID;
		Input::Key key;
		Input::KeyModifier modifier;
		Input::KeyCode keyCode;
	};
	struct TextInputEvent : Signal<TextInputEvent>
	{
		IInputSystem& inputSubSystem;
		u8String string;
	};
	struct SelectedEvent : Signal<SelectedEvent>
	{
		IInputSystem& inputSystem;
	};
	struct DeselectedEvent : Signal<DeselectedEvent>
	{
		IInputSystem& inputSystem;
	};
}
