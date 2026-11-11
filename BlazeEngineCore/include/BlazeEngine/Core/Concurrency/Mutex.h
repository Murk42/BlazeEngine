#pragma once

namespace Blaze
{
	class Mutex
	{
	public:
		Mutex();
		Mutex(const Mutex&) = delete;
		Mutex(Mutex&&) = delete;
		~Mutex();

		void Lock();
		bool TryLock();
		void Unlock();

		void LockShared();
		bool TryLockShared();
		void UnlockShared();

		Mutex& operator=(const Mutex&) = delete;
		Mutex& operator=(Mutex&&) = delete;
	private:
		alignas(8) char storage[8];
	};

	class LockGuard
	{
	public:
		inline LockGuard(Mutex& mutex) : mutex(mutex) { mutex.Lock(); }
		inline ~LockGuard() { mutex.Unlock(); }
	private:
		Mutex& mutex;
	};

	class SharedLockGuard
	{
	public:
		inline SharedLockGuard(Mutex& mutex) : mutex(mutex) { mutex.LockShared(); }
		inline ~SharedLockGuard() { mutex.UnlockShared(); }
	private:
		Mutex& mutex;
	};
}