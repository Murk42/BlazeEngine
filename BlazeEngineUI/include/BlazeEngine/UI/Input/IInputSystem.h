#pragma once
#include <BlazeEngine/Runtime/IO/InputTypes.h>
#include <BlazeEngine/UI/Input/InputComponent.h>

namespace Blaze::UI
{
	class BLAZE_API IInputSystem
	{
	public:
		virtual ~IInputSystem() = default;

		virtual void Select(InputComponent& node) = 0;
		virtual InputComponent* GetSelected() const = 0;
		virtual bool Deselect() = 0;
	protected:
		virtual bool CaptureMouse(InputComponent& node, Input::MouseID mouseID) = 0;
		virtual Input::MouseID GetCapturedMouse(const InputComponent& node) = 0;
		virtual bool FreeMouse(InputComponent& node) = 0;

		bool Selected(InputComponent& node, const SelectedEvent& event);
		bool Deselected(InputComponent& node, const DeselectedEvent& event);

		friend class InputComponent;
	};
}