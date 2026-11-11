#include "pch.h"
#include "BlazeEngine/UI/Input/IInputSystem.h"

#include "BlazeEngine/UI/Input/InputComponent.h"

namespace Blaze::UI
{
	bool IInputSystem::Selected(InputComponent& node, const SelectedEvent& event)
	{
		if (!node.IsSelectable() || node.activeInputSystem != nullptr)
			return false;

		node.activeInputSystem = this;

		(void)node.Selected(event);

		return true;
	}
	bool IInputSystem::Deselected(InputComponent& node, const DeselectedEvent& event)
	{
		if (node.activeInputSystem != this)
			return false;

		(void)node.Deselected(event);
		node.activeInputSystem = nullptr;

		return true;
	}
}
