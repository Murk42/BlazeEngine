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
		Array<InputComponent&> hits;
		Node* blockingNode;
		bool insideWindow;

		InputComponent* capturingNode;
		WindowMouseCaptureHandle mouseCaptureHandle;
	};	

	template<typename T>
	concept HitTestBasedEvent = OneOf<T, Input::MouseMotionEvent, Input::MouseButtonDownEvent, Input::MouseButtonUpEvent, Input::MouseScrollEvent>;

	template<typename T>
	concept SelectionBasedEvent = OneOf<T, Input::KeyDownEvent, Input::KeyUpEvent, Input::TextInputEvent>;

	Engine::InputSystem::InputSystem(Window& window)
		: window(window), selectedNode(nullptr)
	{

	}
	Engine::InputSystem::~InputSystem()
	{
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
			BLAZE_LOG_WARNING("A disabled inputComponent cannot capture the mouse");
			return false;
		}

		auto it = pointerMap.Find(mouseID);

		if (it.IsNull())
			return false;

		PointerData& pointerData = it->value;

		bool returnedValue = window.CaptureMouse(mouseID, pointerData.mouseCaptureHandle);

		if (returnedValue)
		{
			pointerData.capturingNode = &inputComponent;
			EventHandlerData<WindowMouseCaptureHandle::CapturedMouseEvent> handler;
			handler.Set<&Engine::InputSystem::CapturedMouseEvent>(*this);
			pointerData.mouseCaptureHandle.SetEventHandlerData(std::move(handler));
		}

		return returnedValue;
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
				pointerData.capturingNode = nullptr;
				return pointerData.mouseCaptureHandle.ReleaseMouseCapture();
			}

		return false;
	}
	void Engine::InputSystem::HandleMouseMotionEvent(Input::MouseID mouseID, Vec2f pos, ArrayView<Node&> newHits, Node* newBlockingNode)
	{
		PointerData& pointerData = pointerMap.Insert(mouseID).iterator->value;

		if (!pointerData.insideWindow)
		{
			pointerData.hits.Clear();
			pointerData.blockingNode = nullptr;
		}

		Array<InputComponent&> oldHits = std::move(pointerData.hits);
		Node* oldBlockingNode = pointerData.blockingNode;

		bool hitDataChanged = false;

		//Signal all nodes that the mouse left
		for (InputComponent& oldNode : oldHits)
		{	
			if (std::ranges::find(newHits, &oldNode.node, [](auto& a) { return &a; }) == newHits.BehindIterator())
			{
				hitDataChanged = true;

				oldNode.MouseHitStatusChanged(MouseHitStatusChangedEvent{
					                      .inputSubSystem = *this,
					                      .oldHitStatus = oldBlockingNode == &oldNode.node ? Node::HitStatus::HitBlocking : Node::HitStatus::HitNotBlocking,
					                      .newHitStatus = Node::HitStatus::NotHit,
					                      .pos = pos
				                      });
			}
		}

		pointerData.hits.ReserveExactly(newHits.Count());

		//Signal all nodes that the mouse entered
		for (Node& newNode : newHits)
		{
			InputComponent* newinputComponent = newNode.GetComponent<InputComponent>();

			if (newinputComponent == nullptr)
				continue;

			if (std::ranges::find(oldHits, &newNode, [](auto& a) { return &a.node; }) == oldHits.BehindIterator())
			{
				hitDataChanged = true;

				newinputComponent->MouseHitStatusChanged(MouseHitStatusChangedEvent{
					                      .inputSubSystem = *this,
					                      .oldHitStatus = Node::HitStatus::NotHit,
					                      .newHitStatus = newBlockingNode == &newNode ? Node::HitStatus::HitBlocking : Node::HitStatus::HitNotBlocking,
					                      .pos = pos
				                      });
			}

			pointerData.hits.AddBack(*newinputComponent);
		}

		pointerData.blockingNode = newBlockingNode;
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
				return Input::EventProcessedState::Processed;
			},
			[&]<HitTestBasedEvent T>(const T& event) -> Input::EventProcessedState {
				PointerData& pointerData = GetPointerData(event.mouseID, event.pos);

				if constexpr (SameAs<T, Input::MouseButtonDownEvent>)
					if (pointerData.hits.Empty())
						Deselect();

				for (InputComponent& node : pointerData.hits)
					SignalInputEvent(node, event);

				return pointerData.blockingNode == nullptr ? Input::EventProcessedState::Processed : Input::EventProcessedState::Consumed;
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
	void Engine::InputSystem::CapturedMouseEvent(const WindowMouseCaptureHandle::CapturedMouseEvent& genericEvent)
	{
		genericEvent.Visit<Input::EventProcessedState>(Visitor{
			[]()
			{
				return Input::EventProcessedState::Processed;
			},
			[&](const WindowMouseCaptureHandle::MouseCaptureLostEvent& event)
			{
				return Input::EventProcessedState::Processed;
			},
			[&]<typename T>(const T& event)
			{
				auto it = pointerMap.Find(event.mouseID);

				if (it.IsNull())
				{
					BLAZE_LOG_ERROR("Input system received a captured mouse event but couldn't find it in its map");
					return Input::EventProcessedState::NotProcessed;
				}

				const PointerData& pointerData = it->value;

				if (pointerData.capturingNode == nullptr)
				{
					BLAZE_LOG_ERROR("Input system received a captured mouse event no node is set as capturing");
					return Input::EventProcessedState::NotProcessed;
				}

				SignalInputEvent(*pointerData.capturingNode, event);

				return pointerData.blockingNode == nullptr ? Input::EventProcessedState::Processed : Input::EventProcessedState::Consumed;
			} });
	}
	void Engine::InputSystem::ThrowSyntheticMouseMotionEvent() const
	{
		auto mice = Input::GetMice();

		for (auto& mouse : mice)
			if (mouse.window == &window)
			{
				Input::MouseMotionEvent event{
					.window = window,
					.timeNS = 0,
					.mouseID = mouse.id,
					.delta = { 0, 0},
					.pos = mouse.pos,
				};

				window.AddInputEvent(event);
			}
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
