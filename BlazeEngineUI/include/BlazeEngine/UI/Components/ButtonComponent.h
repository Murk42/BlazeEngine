#pragma once
#include "BlazeEngine/UI/Input/InputComponent.h"

namespace Blaze::UI
{
	class BLAZE_API ButtonComponent : public Component
	{
	public:
		/*
			This function is called only when the button is intentionally pressed, and should be used as the
			high level result.

			This means, while the button is down and the mouse is hovering over the button, then if the left
			click is released the button is pressed.

			For example, if the button is down but the mouse isn't hovering over the button, then if the left
			click is released the button isn't considered to be pressed. Or if the button is down and the mouse
			is hovering over the button but the button has been disabled, unselected or the pressable flag has
			been set to false before the left click is released, the button isn't considered to be pressed.
		*/
		mutable Signaler<> Pressed;
		/*
			This function is called when the button changes it's down state, regardless if it was done by the
			user intentionally or not.

			It can be used to update the visual state of the button.
		*/
		mutable Signaler<> IsDownChanged;
		/*
			This function is called when the mouse enters or leaves the button.

			It can be used to update the visual state of the button.
		*/
		mutable Signaler<> IsMouseOverChanged;
		mutable Signaler<> PressableFlagChanged;

		InputComponent& inputComponent;

		ButtonComponent(InputComponent& inputComponent);
		~ButtonComponent() override = default;

		void SetPressableFlag(bool newPressable);

		inline bool IsDown() const { return pressed; }
		inline bool IsMouseOver() const { return mouseOver; }
		inline bool IsPressable() const { return pressable; }
	private:
		bool pressable : 1;
		bool mouseOver : 1;
		bool pressed : 1;

		void Unpress(bool byPointer, Vec2f pos, bool runPressedEventCallback);

		void MouseButtonDown(const MouseButtonDownEvent& event);
		SIGNAL_SUBSCRIPTION(ButtonComponent, MouseButtonDown, inputComponent.MouseButtonDown);

		void MouseButtonUp(const MouseButtonUpEvent& event);
		SIGNAL_SUBSCRIPTION(ButtonComponent, MouseButtonUp, inputComponent.MouseButtonUp);

		void MouseHitStatusChanged(const MouseHitStatusChangedEvent& event);
		SIGNAL_SUBSCRIPTION(ButtonComponent, MouseHitStatusChanged, inputComponent.MouseHitStatusChanged);

		void Deselected(const DeselectedEvent&);
		SIGNAL_SUBSCRIPTION(ButtonComponent, Deselected, inputComponent.Deselected);
	};
}