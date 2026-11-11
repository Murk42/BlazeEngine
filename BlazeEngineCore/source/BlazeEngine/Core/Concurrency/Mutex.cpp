#include "pch.h"
#include "BlazeEngine/Core/Concurrency/Mutex.h"
#include "BlazeEngine/Core/Platform/Windows.h"

namespace Blaze
{
#ifdef BLAZE_PLATFORM_WINDOWS\

	static_assert(sizeof(SRWLOCK) == sizeof(Mutex), "SRWLOCK size changed!");

	Mutex::Mutex()
	{
		InitializeSRWLock(reinterpret_cast<PSRWLOCK>(storage));
	}
	Mutex::~Mutex()
	{
#ifdef BLAZE_DEBUG
		if (!TryLock())
		{
			BLAZE_LOG_FATAL("Mutex is not unlocked when destructing");
		}

		Unlock();
#endif
	}
	void Mutex::Lock()
	{
		AcquireSRWLockExclusive(reinterpret_cast<PSRWLOCK>(storage));
	}
	bool Mutex::TryLock()
	{
		return TryAcquireSRWLockExclusive(reinterpret_cast<PSRWLOCK>(storage));
	}
	void Mutex::Unlock()
	{
		ReleaseSRWLockExclusive(reinterpret_cast<PSRWLOCK>(storage));
	}
	void Mutex::LockShared()
	{
		AcquireSRWLockShared(reinterpret_cast<PSRWLOCK>(storage));
	}
	bool Mutex::TryLockShared()
	{
		return TryAcquireSRWLockShared(reinterpret_cast<PSRWLOCK>(storage));
	}
	void Mutex::UnlockShared()
	{
		ReleaseSRWLockShared(reinterpret_cast<PSRWLOCK>(storage));
	}
#endif
}
