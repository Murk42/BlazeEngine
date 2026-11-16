 #include "pch.h"
#include "BlazeEngine/UI/Input/EngineInputSystem.h"
#include "BlazeEngine/Core/Debug/Logger.h"
#include "BlazeEngine/Runtime/IO/Input.h"
#include "BlazeEngine/Runtime/IO/WindowMouseCaptureHandle.h"
#include "BlazeEngine/UI/Input/InputComponent.h"
#include <ranges>

#include "BlazeEngine/Core/Console/Console.h"

 namespace Blaze::UI
{
	struct Engine::InputSystem::PointerData
	{
		struct SignalledHit
		{
			InputComponent* component;
			//The status the node was last told, never NotHit
			Node::HitStatus status;
		};

		//Nodes that were signalled as hit (sent MouseHitStatusChanged), derived from the raycast result and the capture state
		Array<SignalledHit> hits;
		//Blocking node of the signalled hits, used to decide if an event is consumed. It isn't required to have an input component
		Node* blockingNode = nullptr;

		//Result of the last raycast, regardless of the capture state
		Array<Node&> rawHits;
		Node* rawBlockingNode = nullptr;
		//Window position of the last mouse motion event
		Vec2f pos = { 0, 0 };

		bool insideWindow = false;
		//True if the last mouse motion event was captured, but not by this input system
		bool capturedElsewhere = false;

		//Incremented by every UpdateSignalledHits call, used to detect a nested call made from a hit status handler
		uint64 hitUpdateGeneration = 0;

		InputComponent* capturingNode = nullptr;
		WindowMouseCaptureHandle mouseCaptureHandle;
	};

	template<typename T>
	concept HitTestBasedEvent = OneOf<T, Input::MouseMotionEvent, Input::MouseButtonDownEvent, Input::MouseButtonUpEvent, Input::MouseScrollEvent>;

	template<typename T>
	concept SelectionBasedEvent = OneOf<T, Input::KeyDownEvent, Input::KeyUpEvent, Input::TextInputEvent>;

	Engine::InputSystem::InputSystem(Window& window)
		: window(window), selectedNode(nullptr), syntheticMouseMotionEventPending(false)
	{

	}
	Engine::InputSystem::~InputSystem()
	{
		//Release the captures while the pointer map is still intact, because releasing calls MouseCaptureLost
		for (auto& [mouseID, pointerData] : pointerMap)
		{
			pointerData.capturingNode = nullptr;
			pointerData.mouseCaptureHandle.ReleaseMouseCapture();
		}
	}
	
	void Engine::InputSystem::Select(InputComponent& newSelectedNode)
	{
		if (selectedNode == &newSelectedNode)
			return;

		if (!newSelectedNode.node.IsEnabled())
			return;

		if (!newSelectedNode.IsSelectable())
			return;

		InputComponent* oldSelectedNode = selectedNode;
		selectedNode = &newSelectedNode;

		if (oldSelectedNode != nullptr)
			Deselected(*oldSelectedNode, DeselectedEvent{ .inputSystem = *this });

		Selected(newSelectedNode, SelectedEvent{ .inputSystem = *this });
	}
	InputComponent* Engine::InputSystem::GetSelected() const
	{
		return selectedNode;
	}
	bool Engine::InputSystem::Deselect()
	{
		if (selectedNode == nullptr)
			return false;

		InputComponent* oldSelectedNode = selectedNode;
		selectedNode = nullptr;

		return Deselected(*oldSelectedNode, DeselectedEvent{ .inputSystem = *this });
	}
	bool Engine::InputSystem::CaptureMouse(InputComponent& inputComponent, Input::MouseID mouseID)
	{
		if (!inputComponent.node.IsEnabled())
		{
			BLAZE_LOG_ERROR("A disabled inputComponent cannot capture the mouse");
			return false;
		}

		auto it = pointerMap.Find(mouseID);

		if (it.IsNull())
			return false;

		PointerData& pointerData = it->value;

		EventHandlerData<WindowMouseCaptureHandle::MouseCaptureLostEvent> handler;
		handler.Set<&InputSystem::MouseCaptureLost>(*this);
		pointerData.mouseCaptureHandle.SetEventHandlerData(std::move(handler));

		if (!window.CaptureMouse(mouseID, pointerData.mouseCaptureHandle))
			return false;

		pointerData.capturingNode = &inputComponent;
		pointerData.capturedElsewhere = false;

		//All other nodes stop being hit while the mouse is captured
		UpdateSignalledHits(pointerData);

		return true;
	}
	Input::MouseID Engine::InputSystem::GetCapturedMouse(const InputComponent& node)
	{
		for (auto& [mouseID, pointerData] : pointerMap)
			if (pointerData.capturingNode == &node)
				return mouseID;

		return Input::MouseID::Invalid();
	}
	bool Engine::InputSystem::FreeMouse(InputComponent& node)
	{
		for (auto& [mouseID, pointerData] : pointerMap)
			if (pointerData.capturingNode == &node)
			{
				//Cleared before releasing so that MouseCaptureLost knows the capture was released intentionally
				pointerData.capturingNode = nullptr;
				const bool released = pointerData.mouseCaptureHandle.ReleaseMouseCapture();

				//The raycast result is kept up to date during the capture, so the other nodes can be signalled right away
				UpdateSignalledHits(pointerData);

				return released;
			}

		return false;
	}
	void Engine::InputSystem::HandleMouseMotionEvent(const Input::MouseMotionEvent& event, ArrayView<Node&> newHits, Node* newBlockingNode)
	{
		//shortcut: if a layer above consumes the synthetic event this stays set until a motion event reaches this engine, which
		//is fine while that layer covers it. Upgrade to a per frame reset if a covered engine must still trigger re-hit tests
		syntheticMouseMotionEventPending = false;

		PointerData& pointerData = GetPointerData(event.mouseID, event.pos);

		pointerData.pos = event.pos;

		//Nodes can't be hit while the mouse is outside the window (possible while the mouse is captured)
		if (pointerData.insideWindow)
		{
			pointerData.rawHits = newHits;
			pointerData.rawBlockingNode = newBlockingNode;
		}
		else
		{
			pointerData.rawHits.Clear();
			pointerData.rawBlockingNode = nullptr;
		}

		pointerData.capturedElsewhere = event.captured && pointerData.capturingNode == nullptr;

		UpdateSignalledHits(pointerData);
	}
	void Engine::InputSystem::UpdateSignalledHits(PointerData& pointerData)
	{
		using SignalledHit = PointerData::SignalledHit;

		//Returns hits.Count() if the component isn't found
		auto FindHit = [](const Array<SignalledHit>& hits, const InputComponent* component) {
			return hits.Find([&](const SignalledHit& hit) { return hit.component == component; });
			};
		auto GetHitStatus = [&](const Node& node) {
			return pointerData.rawBlockingNode == &node ? Node::HitStatus::HitBlocking : Node::HitStatus::HitNotBlocking;
			};

		//Compute the hits that should be signalled for the current capture state, in raycast order
		Array<SignalledHit> newHits;
		Node* newBlockingNode = nullptr;

		if (pointerData.capturingNode != nullptr)
		{
			//Only the capturing node, and only if the raycast reached it (it isn't hidden behind a blocking node)
			for (Node& node : pointerData.rawHits)
				if (&node == &pointerData.capturingNode->node)
				{
					newHits.AddBack(SignalledHit{ pointerData.capturingNode, GetHitStatus(node) });
					if (pointerData.rawBlockingNode == &node)
						newBlockingNode = &node;
					break;
				}
		}
		else if (!pointerData.capturedElsewhere)
		{
			newHits.ReserveExactly(pointerData.rawHits.Count());
			for (Node& node : pointerData.rawHits)
				if (InputComponent* inputComponent = node.GetComponent<InputComponent>())
					newHits.AddBack(SignalledHit{ inputComponent, GetHitStatus(node) });

			//The blocking node is kept even if it has no input component, it still blocks the event
			newBlockingNode = pointerData.rawBlockingNode;
		}

		//Find the differences before signalling, the handlers might capture or free the mouse which calls this function again.
		//The old status is the one stored with the hit, so a node always receives the status it was last told
		struct HitStatusChange
		{
			InputComponent* component;
			Node::HitStatus oldHitStatus;
			Node::HitStatus newHitStatus;
		};
		Array<HitStatusChange> changes;

		for (const SignalledHit& oldHit : pointerData.hits)
			if (FindHit(newHits, oldHit.component) == newHits.Count())
				changes.AddBack(HitStatusChange{ oldHit.component, oldHit.status, Node::HitStatus::NotHit });

		//Covers both nodes that entered and nodes that stay hit but whose blocking status changed
		for (const SignalledHit& newHit : newHits)
		{
			const uintMem index = FindHit(pointerData.hits, newHit.component);
			const Node::HitStatus oldHitStatus = index == pointerData.hits.Count() ? Node::HitStatus::NotHit : pointerData.hits[index].status;

			if (oldHitStatus != newHit.status)
				changes.AddBack(HitStatusChange{ newHit.component, oldHitStatus, newHit.status });
		}

		pointerData.blockingNode = newBlockingNode;

		//Each change is committed right before it is signalled, so 'hits' always holds exactly what every node was told.
		//If a handler captures or frees the mouse, the nested call diffs against that and brings every node up to date,
		//which makes the remaining changes here stale, so they are dropped
		const uint64 generation = ++pointerData.hitUpdateGeneration;
		const Vec2f pos = pointerData.pos;

		for (const HitStatusChange& change : changes)
		{
			const uintMem index = FindHit(pointerData.hits, change.component);
			if (change.newHitStatus == Node::HitStatus::NotHit)
				pointerData.hits.EraseAt(index);
			else if (index == pointerData.hits.Count())
				pointerData.hits.AddBack(SignalledHit{ change.component, change.newHitStatus });
			else
				pointerData.hits[index].status = change.newHitStatus;

			change.component->MouseHitStatusChanged(MouseHitStatusChangedEvent{
				.inputSubSystem = *this,
				.oldHitStatus = change.oldHitStatus,
				.newHitStatus = change.newHitStatus,
				.pos = pos
				});

			if (pointerData.hitUpdateGeneration != generation)
				return;
		}

		//Same contents as 'hits' now, but in raycast order, which is the order input events are signalled in
		pointerData.hits = std::move(newHits);
	}
	Input::EventProcessedState Engine::InputSystem::ProcessInputEvent(const Input::GenericInputEvent& genericEvent)
	{
		return genericEvent.Visit<Input::EventProcessedState>(Visitor{
			[&](const Input::MouseEntersWindowEvent& event) -> Input::EventProcessedState {
				PointerData& pointerData = GetPointerData(event.mouseID, event.pos);
				pointerData.insideWindow = true;
				return Input::EventProcessedState::Processed;
			},
			[&](const Input::MouseLeavesWindowEvent& event) -> Input::EventProcessedState {
				PointerData& pointerData = GetPointerData(event.mouseID, event.pos);
				pointerData.insideWindow = false;

				//Nodes can't be hit outside the window, signal it now instead of waiting for the next mouse motion event
				pointerData.pos = event.pos;
				pointerData.rawHits.Clear();
				pointerData.rawBlockingNode = nullptr;
				UpdateSignalledHits(pointerData);

				return Input::EventProcessedState::Processed;
			},
			[&]<HitTestBasedEvent T>(const T& event) -> Input::EventProcessedState {
				PointerData& pointerData = GetPointerData(event.mouseID, event.pos);

				//Captured by this input system, only the capturing node receives the event, wherever the mouse is
				if (pointerData.capturingNode != nullptr)
				{
					SignalInputEvent(*pointerData.capturingNode, event);
					return Input::EventProcessedState::Consumed;
				}

				//Captured by someone else (another UI engine or a layer)
				if (event.captured)
					return Input::EventProcessedState::NotProcessed;

				if constexpr (SameAs<T, Input::MouseButtonDownEvent>)
					if (pointerData.hits.Empty())
						Deselect();

				//The handlers might capture the mouse, which changes the signalled hits, so they are copied first
				Array<InputComponent&> targets;
				targets.ReserveExactly(pointerData.hits.Count());
				for (const PointerData::SignalledHit& hit : pointerData.hits)
					targets.AddBack(*hit.component);
				const bool blocked = pointerData.blockingNode != nullptr;

				for (InputComponent& node : targets)
					SignalInputEvent(node, event);

				//An event that made a node capture the mouse is consumed, even if the node isn't blocking
				return blocked || pointerData.capturingNode != nullptr ? Input::EventProcessedState::Consumed : Input::EventProcessedState::Processed;
			},
			[&]<SelectionBasedEvent T>(const T& event) -> Input::EventProcessedState {
				if (selectedNode == nullptr)
					return Input::EventProcessedState::NotProcessed;

				SignalInputEvent(*selectedNode, event);

				return Input::EventProcessedState::Consumed;
			},
			[]() -> Input::EventProcessedState { return Input::EventProcessedState::NotProcessed; }
		});
	}
	auto Engine::InputSystem::GetPointerData(Input::MouseID mouseID, Vec2f pos) -> PointerData&
	{
		auto [it, inserted] = pointerMap.Insert(mouseID);
		
		if (it.IsNull())
		{
			BLAZE_LOG_FATAL("Insert on map returned a null iterator");
		}
		if (inserted)
		{
			const auto size = Vec2f(window.GetSize());
			it->value.insideWindow = pos.x >= 0.0f && pos.y >= 0.0f && pos.x < size.x && pos.y < size.y;
		}

		return it->value;
	}
	void Engine::InputSystem::MouseCaptureLost(const WindowMouseCaptureHandle::MouseCaptureLostEvent& event)
	{
		for (auto& [mouseID, pointerData] : pointerMap)
			if (&pointerData.mouseCaptureHandle == &event.handle)
			{
				InputComponent* lostCapturingNode = pointerData.capturingNode;

				//The capture was released through FreeMouse, which already handled everything
				if (lostCapturingNode == nullptr)
					return;

				//The capture was lost without FreeMouse being called (e.g. the window was destroyed or the mouse was released
				//directly through the window)
				pointerData.capturingNode = nullptr;
				UpdateSignalledHits(pointerData);

				//The node is notified by being deselected. ButtonComponent cancels its press when deselected
				if (selectedNode == lostCapturingNode)
					Deselect();

				return;
			}
	}
	void Engine::InputSystem::ThrowSyntheticMouseMotionEvent()
	{
		if (syntheticMouseMotionEventPending)
			return;

		syntheticMouseMotionEventPending = true;

		for (auto& mouse : Input::GetMice())
			if (mouse.window == &window)
				window.AddInputEvent(Input::MouseMotionEvent{
					.window = window,
					.timeNS = 0,
					.mouseID = mouse.id,
					.delta = { 0, 0 },
					.pos = mouse.pos,
					});
	}
	void Engine::InputSystem::NodeDestroyed(const Screen::NodeDestroyedSignal& signal)
	{
		Node& node = signal.node;

		//The node is dropped without being signalled, it is being destroyed. The selection is handled by ~InputComponent
		for (auto& [mouseID, pointerData] : pointerMap)
		{
			if (pointerData.capturingNode != nullptr && &pointerData.capturingNode->node == &node)
			{
				//Cleared before releasing so that MouseCaptureLost doesn't signal anything
				pointerData.capturingNode = nullptr;
				pointerData.mouseCaptureHandle.ReleaseMouseCapture();
			}

			pointerData.hits.EraseIf([&](const PointerData::SignalledHit& hit) { return &hit.component->node == &node; });
			if (pointerData.blockingNode == &node)
				pointerData.blockingNode = nullptr;

			//Only a node the mouse was over can change what is under the mouse
			if (pointerData.rawHits.Erase(node))
			{
				if (pointerData.rawBlockingNode == &node)
					pointerData.rawBlockingNode = nullptr;

				ThrowSyntheticMouseMotionEvent();
			}
		}
	}
	void Engine::InputSystem::SubtreeEnabledStateChanged(const Screen::SubtreeEnabledStateChangedSignal& signal)
	{
		//The nodes are still alive, so the stale hits are kept until the synthetic event updates them
		ThrowSyntheticMouseMotionEvent();
	}
	template<typename T>
	void Engine::InputSystem::SignalInputEvent(InputComponent& node, const T& event)
	{
		if constexpr (SameAs<T, Input::MouseMotionEvent>)
			node.MouseMotion(MouseMotionEvent{ .inputSubSystem = *this, .mouseID = event.mouseID, .delta = event.delta, .pos = event.pos });
		else if constexpr (SameAs<T, Input::MouseButtonDownEvent>)
			node.MouseButtonDown(MouseButtonDownEvent{ .inputSubSystem = *this, .mouseID = event.mouseID, .button = event.button, .combo = event.combo, .pos = event.pos });
		else if constexpr (SameAs<T, Input::MouseButtonUpEvent>)
			node.MouseButtonUp(MouseButtonUpEvent{ .inputSubSystem = *this, .mouseID = event.mouseID, .button = event.button, .combo = event.combo, .pos = event.pos });
		else if constexpr (SameAs<T, Input::MouseScrollEvent>)
			node.MouseScroll(MouseScrollEvent{ .inputSubSystem = *this, .amount = event.amount, .direction = event.direction, .pos = event.pos });
		else if constexpr (SameAs<T, Input::KeyDownEvent>) 
			node.KeyDown(KeyDownEvent{ .inputSubSystem = *this, .keyboardID = event.keyboardID, .key = event.key, .modifier = event.modifier, .keyCode = event.keyCode, .repeat = event.repeat });
		else if constexpr (SameAs<T, Input::KeyUpEvent>)
			node.KeyUp(KeyUpEvent{ .inputSubSystem = *this, .keyboardID = event.keyboardID, .key = event.key, .modifier = event.modifier, .keyCode = event.keyCode });
		else if constexpr (SameAs<T, Input::TextInputEvent>)
			node.TextInput(TextInputEvent{ .inputSubSystem = *this, .string = event.string });
		else
			static_assert(false, "Trying to signal an invalid event");
	}
}
