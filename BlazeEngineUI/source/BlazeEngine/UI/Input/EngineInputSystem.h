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

		/*
			Stores the raycast result for the mouse and updates which nodes are signalled as hit. Called for every mouse
			motion event, captured or not. 'event.captured' is used to detect a capture held by someone else (another
			UI engine or a layer), in which case none of this system's nodes are signalled as hit.
		*/
		void HandleMouseMotionEvent(const Input::MouseMotionEvent& event, ArrayView<Node&> newHits, Node* blockingNode);
		Input::EventProcessedState ProcessInputEvent(const Input::GenericInputEvent& event);

		void NodeDestroyed(const Screen::NodeDestroyedSignal& signal);
		void SubtreeEnabledStateChanged(const Screen::SubtreeEnabledStateChangedSignal& signal);

		InputSystem& operator=(const InputSystem&) = delete;
		InputSystem& operator=(InputSystem&&) = delete;
	private:
		struct PointerData;

		Window& window;
		InputComponent* selectedNode;
		Map<Input::MouseID, PointerData> pointerMap;
		//Set when a synthetic mouse motion event is queued and cleared by the next mouse motion event, so only one is queued at a time
		bool syntheticMouseMotionEventPending;

		PointerData& GetPointerData(Input::MouseID mouseID, Vec2f pos);
		void MouseCaptureLost(const WindowMouseCaptureHandle::MouseCaptureLostEvent& event);
		/*
			Compares the signalled hits with the stored raycast result, filtered by the capture state, and sends
			MouseHitStatusChanged to every node whose hit state changed:
				- captured by this system: only the capturing node, if the raycast reached it
				- captured by someone else: no nodes
				- not captured: all raycast hits
		*/
		void UpdateSignalledHits(PointerData& pointerData);

		template<typename T>
		void SignalInputEvent(InputComponent& node, const T& event);

		//Queues a mouse motion event for every mouse in the window, so the whole application (not just this engine) hit tests
		//again. Used when the hit state can change without the mouse moving
		void ThrowSyntheticMouseMotionEvent();
	};
}
