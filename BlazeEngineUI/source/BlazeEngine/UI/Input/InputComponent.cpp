#include "pch.h"
#include "BlazeEngine/UI/Input/IInputSystem.h"
#include "BlazeEngine/UI/Input/InputComponent.h"

namespace Blaze::UI
{
	InputComponent::InputComponent(Node& node)
		: Component(node), activeInputSystem(nullptr), selectable(true)
	{
	}
	InputComponent::~InputComponent()
	{
		Deselect();
	}

	void InputComponent::SetSelectableFlag(bool newSelectable)
	{
		selectable = newSelectable;
		if (!selectable && activeInputSystem != nullptr)
			activeInputSystem->Deselect();
	}
	bool InputComponent::IsSelected() const
	{
		return activeInputSystem != nullptr;
	}
	bool InputComponent::Deselect()
	{
		if (activeInputSystem == nullptr)
			return false;
		return activeInputSystem->Deselect();
	}
	bool InputComponent::CaptureMouse(Input::MouseID mouseID)
	{
		if (activeInputSystem == nullptr)
			return false;

		return activeInputSystem->CaptureMouse(*this, mouseID);
	}
	Input::MouseID InputComponent::GetCapturedMouseID() const
	{
		if (activeInputSystem == nullptr)
			return Input::MouseID::Invalid();

		return activeInputSystem->GetCapturedMouse(*this);
	}
	bool InputComponent::FreeMouse()
	{
		if (activeInputSystem == nullptr)
			return false;

		return activeInputSystem->FreeMouse(*this);
	}
}
