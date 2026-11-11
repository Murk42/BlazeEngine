#include "pch.h"
#include <BlazeEngine/UI/Components/ButtonComponent.h>

#include "BlazeEngine/UI/Input/IInputSystem.h"

namespace Blaze::UI
{
	ButtonComponent::ButtonComponent(InputComponent& inputComponent)
		: Component(inputComponent.node), inputComponent(inputComponent), pressable(true), mouseOver(false), pressed(false)
	{
	}
	void ButtonComponent::SetPressableFlag(bool newPressable)
	{
		if (pressable != newPressable)
		{
			pressable = newPressable;

			if (!newPressable && pressed)
				Unpress(false, Vec2f(0, 0), false);

			(void)PressableFlagChanged();
		}
	}
	void ButtonComponent::Unpress(bool byPointer, Vec2f pos, bool runPressedEventCallback)
	{
		if (runPressedEventCallback)
			(void)Pressed();

		pressed = false;

		inputComponent.FreeMouse();
		(void)IsDownChanged();
	}
	void ButtonComponent::MouseButtonDown(const MouseButtonDownEvent& event)
	{
		if (event.button != Input::MouseButton::Left || pressed)
			return;

		if (pressable)
		{
			pressed = true;
			(void)IsDownChanged();
			event.inputSubSystem.Select(inputComponent);
			inputComponent.CaptureMouse(event.mouseID);
		}

		event.inputSubSystem.Select(inputComponent);
	}
	void ButtonComponent::MouseButtonUp(const MouseButtonUpEvent& event)
	{
		if (event.button != Input::MouseButton::Left)
			return;

		if (pressed)
			Unpress(true, event.pos, mouseOver);
	}
	void ButtonComponent::MouseHitStatusChanged(const MouseHitStatusChangedEvent& event)
	{
		const bool oldHovered = mouseOver;
		mouseOver = event.newHitStatus != Node::HitStatus::NotHit;

		if (mouseOver != oldHovered)
			(void)IsMouseOverChanged();
	}
	void ButtonComponent::Deselected(const DeselectedEvent&)
	{
		Unpress(false, Vec2f(0, 0), false);
	}
}
