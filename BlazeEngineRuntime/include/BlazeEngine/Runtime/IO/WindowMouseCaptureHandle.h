#pragma once
#include "BlazeEngine/Runtime/IO/InputEvents.h"
#include "BlazeEngine/Core/Event/EventHandlerData.h"

namespace Blaze
{
	/*
		Captures a mouse at the OS level, so that its events keep being reported while it is outside of the window.
		Captured mouse events are not redirected, they still go through Window::GetInputEvent with their 'captured'
		field set. The handle is only notified when the capture is lost (released or the window is destroyed).
	*/
	class BLAZE_API WindowMouseCaptureHandle
	{
	public:
		struct MouseCaptureLostEvent { WindowMouseCaptureHandle& handle; };

		WindowMouseCaptureHandle();
		WindowMouseCaptureHandle(EventHandlerData<MouseCaptureLostEvent> eventHandlerData);
		WindowMouseCaptureHandle(WindowMouseCaptureHandle&& other) = delete;
		~WindowMouseCaptureHandle(); 

		bool IsCapturingMouse();
		bool ReleaseMouseCapture();

		void SetEventHandlerData(EventHandlerData<MouseCaptureLostEvent> eventHandlerData);

		WindowMouseCaptureHandle& operator=(WindowMouseCaptureHandle&& other) noexcept = delete;
	private:
		Window* window;
		Input::MouseID mouseID;
		EventHandlerData<MouseCaptureLostEvent> eventHandlerData;

		friend class Window;
	};
}