#pragma once
#include "BlazeEngine/UI/Input/IInputSystem.h"

#include "BlazeEngine/UI/Core/Engine.h"
#include <BlazeEngine/Runtime/IO/WindowMouseCaptureHandle.h>
#include <BlazeEngine/Runtime/IO/Window.h>

namespace Blaze::UI
{
	class Engine::InputSystem final : public IInputSystem
	{
	public:
		explicit InputSystem(Window& window);
		InputSystem(const InputSystem&) = delete;
		InputSystem(InputSystem&&) = delete;
		~InputSystem() override;

		void Select(InputComponent& newSelectedNode) override;
		InputComponent* GetSelected() const override;
		bool Deselect() override;

		bool CaptureMouse(InputComponent& inputComponent, Input::MouseID mouseID) override;
		Input::MouseID GetCapturedMouse(const InputComponent& node) override;
		bool FreeMouse(InputComponent& node) override;

		//TODO when calling this, if the mouse is outside the window hitNodes should be empty
		void HandleMouseMotionEvent(Input::MouseID mouseID, Vec2f pos, ArrayView<Node&> newHits, Node* blockingNode);
		Input::EventProcessedState ProcessInputEvent(const Input::GenericInputEvent& event);

		InputSystem& operator=(const InputSystem&) = delete;
		InputSystem& operator=(InputSystem&&) = delete;
	private:
		struct PointerData;

		Window& window;
		InputComponent* selectedNode;
		Map<Input::MouseID, PointerData> pointerMap;

		PointerData& GetPointerData(Input::MouseID mouseID, Vec2f pos);
		void CapturedMouseEvent(const WindowMouseCaptureHandle::CapturedMouseEvent& event);

		template<typename T>
		void SignalInputEvent(InputComponent& node, const T& event);

		//Throw a mouse motion event to hit test the entire application again
		void ThrowSyntheticMouseMotionEvent() const;
	};
}
