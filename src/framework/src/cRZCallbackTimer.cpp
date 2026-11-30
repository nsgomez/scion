/*
 *  Scion - an open-source implementation of the Maxis GZCOM/RZCOM framework
 *  Copyright (C) 2026  Nelson Gomez (nsgomez) <nelson@ngomez.me>
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation, under
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, see <https://www.gnu.org/licenses/>.
 */

#include <set>
#include "cIGZFramework.h"
#include "cRZCallbackSystemService.h"
#include "cRZCallbackThread.h"
#include "cRZCallbackTimer.h"
#include "cRZCriticalSection.h"
#include "RZStatics.h"

static cRZCallbackThread sSharedCallbackThread;
static cRZCriticalSection sSharedLock;
static std::set<cRZCallbackTimer*> sSharedTimerSet;

cRZCallbackTimer::cRZCallbackTimer() :
	mUseSharedTimer(true),
	mCallback(NULL),
	mResolutionInMs(100),
	mPeriodInMs(1000),
	mIsRunning(false),
	mOneShot(false),
	mTimerHandle(0),
	mCallbackThread(NULL),
	mKeepAliveObj(NULL)
{
	sSharedLock.Lock();
	sSharedTimerSet.insert(this);
	sSharedLock.Unlock();

	mCallbackThread = &sSharedCallbackThread;
	mUseSharedTimer = false;
	EnableSharedTimerUse(true);
}

cRZCallbackTimer::~cRZCallbackTimer()
{
	sSharedLock.Lock();
	std::set<cRZCallbackTimer*>::iterator it = sSharedTimerSet.find(this);
	if (it != sSharedTimerSet.end())
	{
		sSharedTimerSet.erase(it);
	}
	sSharedLock.Unlock();

	if (mIsRunning)
	{
		Stop();
	}

	if (mKeepAliveObj != NULL)
	{
		mKeepAliveObj->Release();
		mKeepAliveObj = NULL;
	}

	mCallback = NULL;
	mContext = NULL;

	if (mCallbackThread != NULL)
	{
		if (mUseSharedTimer)
		{
			mCallbackThread->Release();
		}

		mCallbackThread = NULL;
	}
}

bool cRZCallbackTimer::SetResolution(uint32_t resolutionInMs)
{
	cIGZUnknown* keepAliveObj = mKeepAliveObj;
	if (keepAliveObj != NULL)
	{
		keepAliveObj->AddRef();
	}

	mResolutionInMs = resolutionInMs;
	if (mIsRunning)
	{
		Stop();
		if (mOneShot)
		{
			StartOneShot(0 /* delayInMs */, NULL /* unknownObj */);
		}
		else
		{
			StartPeriodic(0 /* periodInMs */, NULL /* unknownObj */);
		}
	}

	if (keepAliveObj != NULL)
	{
		// FUTURE: what??? Is this supposed to be an AutoRefCount or is something else happening here?
		if (mKeepAliveObj != NULL)
		{
			keepAliveObj->Release();
		}

		mKeepAliveObj = keepAliveObj;
	}

	return true;
}

bool cRZCallbackTimer::GetResolution(uint32_t& resolutionInMs)
{
	resolutionInMs = mResolutionInMs;
	return true;
}

bool cRZCallbackTimer::SetPeriod(uint32_t periodInMs)
{
	cIGZUnknown* keepAliveObj = mKeepAliveObj;
	if (keepAliveObj != NULL)
	{
		keepAliveObj->AddRef();
	}

	mPeriodInMs = periodInMs;
	if (mIsRunning)
	{
		Stop();
		if (mOneShot)
		{
			StartOneShot(0 /* delayInMs */, NULL /* unknownObj */);
		}
		else
		{
			StartPeriodic(0 /* periodInMs */, NULL /* unknownObj */);
		}
	}

	if (keepAliveObj != NULL)
	{
		if (mKeepAliveObj != NULL)
		{
			keepAliveObj->Release();
		}

		mKeepAliveObj = keepAliveObj;
	}

	return true;
}

bool cRZCallbackTimer::GetPeriod(uint32_t& periodInMs)
{
	periodInMs = mPeriodInMs;
	return true;
}

bool cRZCallbackTimer::StartPeriodic(uint32_t periodInMs, cIGZUnknown* unknownObj)
{
	if (mIsRunning || mCallback == NULL)
	{
		return false;
	}

	cIGZUnknown* keepAliveObj = mKeepAliveObj;
	if (keepAliveObj != NULL)
	{
		keepAliveObj->AddRef();
		mKeepAliveObj = keepAliveObj;
	}

	if (periodInMs != 0)
	{
		mPeriodInMs = periodInMs;
	}

	mIsRunning = true;
	if (!(mTimerHandle = mCallbackThread->AddEvent(TimerCallback, this, mPeriodInMs, false /* oneShot */, false /* isFixedInterval */)))
	{
		mIsRunning = false;
		if (mKeepAliveObj != NULL)
		{
			mKeepAliveObj->Release();
		}

		mKeepAliveObj = NULL;
		return false;
	}

	return true;
}

bool cRZCallbackTimer::StartOneShot(uint32_t delayInMs, cIGZUnknown* unknownObj)
{
	if (mIsRunning || mCallback == NULL)
	{
		return false;
	}

	if (delayInMs == 0)
	{
		delayInMs = mPeriodInMs;
	}

	cIGZUnknown* keepAliveObj = mKeepAliveObj;
	if (keepAliveObj != NULL)
	{
		keepAliveObj->AddRef();
		mKeepAliveObj = keepAliveObj;
	}

	mIsRunning = true;
	mOneShot = true;

	if (!(mTimerHandle = mCallbackThread->AddEvent(TimerCallback, this, delayInMs, true /* oneShot */, false /* isFixedInterval */)))
	{
		mIsRunning = false;
		mOneShot = false;

		if (keepAliveObj != NULL)
		{
			keepAliveObj->Release();
		}

		mKeepAliveObj = NULL;
		return false;
	}

	return true;
}

bool cRZCallbackTimer::Stop()
{
	if (mTimerHandle != 0)
	{
		cIGZCallbackThread* thread = mCallbackThread;
		thread->RemoveEvent(mTimerHandle);

		if (mKeepAliveObj != NULL)
		{
			mKeepAliveObj->Release();
			mKeepAliveObj = NULL;
		}

		mTimerHandle = 0;
		mOneShot = false;
		mIsRunning = false;
	}

	return true;
}

bool cRZCallbackTimer::IsRunning()
{
	return mIsRunning;
}

bool cRZCallbackTimer::SetCallbackFunction(void (*callback)(uint32_t context), uint32_t context)
{
	mCallback = reinterpret_cast<void(*)(void*)>(callback);
	mContext = reinterpret_cast<void*>(context);
	return true;
}

bool cRZCallbackTimer::SetCallbackFunction(void (*callback)(void* context), void* context)
{
	mCallback = callback;
	mContext = context;
	return true;
}

bool cRZCallbackTimer::EnableSharedTimerUse(bool enabled)
{
	if (mUseSharedTimer != enabled)
	{
		mUseSharedTimer = enabled;
		if (enabled)
		{
			cIGZFramework* framework = RZGetFramework();
			cIGZCallbackSystemService* service = NULL;

			if (framework != NULL
				&& framework->GetSystemService(RZSRVID_cRZCallbackSystemService, GZIID_cIGZCallbackSystemService, reinterpret_cast<void**>(&service)))
			{
				cIGZCallbackThread* thread = service->AsIGZCallbackThread();
				cIGZCallbackThread* current = mCallbackThread;

				if (current != thread)
				{
					current->Release();
				}

				mCallbackThread = thread;
				if (thread != NULL)
				{
					thread->AddRef();
				}

				service->Release();
			}
			else
			{
				cIGZCallbackThread* fallback = &sSharedCallbackThread;
				mUseSharedTimer = false;

				if (mCallbackThread != fallback)
				{
					if (mCallbackThread != NULL)
					{
						mCallbackThread->Release();
					}

					mCallbackThread = fallback;
				}

				return false;
			}
		}
		else
		{
			mCallbackThread = &sSharedCallbackThread;
		}
	}

	return true;
}

void cRZCallbackTimer::TimerCallback(void* context)
{
	sSharedLock.Lock();

	cRZCallbackTimer* timer = static_cast<cRZCallbackTimer*>(context);
	std::set<cRZCallbackTimer*>::iterator it = sSharedTimerSet.find(timer);

	if (it == sSharedTimerSet.end())
	{
		sSharedLock.Unlock();
		return;
	}

	void (*callback)(void*) = timer->mCallback;
	cIGZUnknown* keepAliveObj = timer->mKeepAliveObj;
	void* callbackArg = timer->mContext;
	bool oneShot = timer->mOneShot;

	if (keepAliveObj != NULL)
	{
		keepAliveObj->AddRef();
	}

	if (oneShot)
	{
		cIGZUnknown* keepAliveObj2 = timer->mKeepAliveObj;
		if (keepAliveObj2 != NULL)
		{
			keepAliveObj2->Release();
			timer->mKeepAliveObj = NULL;
		}

		timer->mTimerHandle = 0;
		timer->mIsRunning = false;
		timer->mOneShot = false;
	}

	sSharedLock.Unlock();

	if (callback != NULL)
	{
		callback(callbackArg);
	}

	if (keepAliveObj != NULL)
	{
		keepAliveObj->Release();
	}
}