#pragma once
#include "BlazeEngine/Core/BlazeEngineCoreDefines.h"
#include <atomic>

namespace Blaze
{
	using ThreadBasicFunction = int(*)(void*);
	template<typename F, typename ... Args>
	concept ThreadGenericFunction = 
		std::invocable<std::decay_t<F>, std::decay_t<Args>...> &&
		SameAs<std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>, int> &&
		(!SameAs<std::decay_t<F>, ThreadBasicFunction>);

	enum class ThreadPriority
	{
		Idle,
		Lowest,
		Low,
		Normal,
		High,
		Highest,
		TimeCritical
	};

	class BLAZE_API Thread
	{
	public:
		using ThreadID = uint32;

		Thread();
		Thread(const Thread&) = delete;
		Thread(Thread&&) noexcept;
		~Thread();

		inline bool Empty() const { return handle == nullptr; }
		void Release();

		void SetThreadName(u8StringView name);
		u8String GetThreadName() const;

		/*
			Returns true on success, false otherwise
		*/
		template<typename ... Args, ThreadGenericFunction<Args...> F>
		bool Run(F&& func, Args&& ... parameters);
		/*
			Returns true on success, false otherwise
		*/
		bool Run(ThreadBasicFunction function, void* userData);
		
		/*
			The timeout is in seconds, returns false if the timeout period elapsed, returns true if the thread has finished.
		*/
		bool WaitToFinish(float timeout = FLT_MAX) const;
		bool IsRunning() const;
		/*
			Returns true if the thread has finished and its exit code is set, returns false if the thread is still running
		*/
		bool GetExitCode(uint& code) const;

		void SetThreadPriority(ThreadPriority newPriority);
		ThreadPriority GetThreadPriority();

		ThreadID GetThreadID() const { return id; }

		inline void* GetHandle() const { return handle; }
		void* ReleaseOwnership();

		Thread& operator=(const Thread&) = delete;
		Thread& operator=(Thread&&) noexcept;
	private:
		void* handle;
		ThreadID id;

		bool RunInternal(ThreadBasicFunction function, void* userData);
	};

	template<typename ... Args, ThreadGenericFunction<Args...> F>
	inline bool Thread::Run(F&& func, Args&& ... args)
	{
		struct ThreadArgumentData
		{
			std::atomic_flag dataCopied;
			RemoveReference<F> function; //Store the function
			std::tuple<std::decay_t<Args>...> argsTuple; //Store the VALUE of the object
		};

		auto wrapperFunction = [](void* userData) -> int
			{
				ThreadArgumentData* argumentData = static_cast<ThreadArgumentData*>(userData);

				//Move the values
				auto argsTuple = std::move(argumentData->argsTuple);
				auto function = std::move(argumentData->function);

				//Signal that the data was moved from argumentData
				argumentData->dataCopied.test_and_set();
				argumentData->dataCopied.notify_all();
				
				return std::apply(std::move(function), std::move(argsTuple));
			};

		ThreadArgumentData argumentData{
			.dataCopied = ATOMIC_FLAG_INIT,
			.function = std::forward<F>(func),
			.argsTuple = std::make_tuple(std::forward<Args>(args)...)
		};

		bool result = RunInternal(wrapperFunction, &argumentData);

		if (!result)
			return false;

		//Wait for the signal that data was moved from argumentData
		argumentData.dataCopied.wait(false);

		return true;

	}
}