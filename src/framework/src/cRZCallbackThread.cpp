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

#include "cRZCallbackThread.h"
#include "cRZCriticalSectionHolder.h"

cRZCallbackThread::cRZCallbackThread() :
	mRunning(false),
	mRefCountEnabled(false),
	mRefCount(0),
	mCallbacks(),
	mTimer(cRZTimer::Units::kTimerUnitMilliseconds),
	mThread(),
	mNextHandle(1),
	mCriticalSection()
{
	mTimer.Start();
	mRunning = true;
}

cRZCallbackThread::~cRZCallbackThread()
{
	mCriticalSection.Lock();

	mRunning = false;
	mCallbacks.clear();

	if (mThread.IsValid())
	{
		mThread.Resume();
		mThread.Wake();
		mThread.Join(INFINITE);
	}

	mCriticalSection.Unlock();
}

bool cRZCallbackThread::QueryInterface(GZIID iid, void** outPtr)
{
	switch (iid)
	{
	case GZIID_cIGZCallbackThread:
		*outPtr = static_cast<cIGZCallbackThread*>(this);
		AddRef();
		return true;

	case GZIID_cIGZUnknown:
		*outPtr = static_cast<cIGZUnknown*>(this);
		AddRef();
		return true;

	default:
		break;
	}

	return false;
}

uint32_t cRZCallbackThread::AddRef()
{
	if (mRefCountEnabled)
	{
		++mRefCount;
		return mRefCount;
	}

	return 1;
}

uint32_t cRZCallbackThread::Release()
{
	if (mRefCountEnabled)
	{
		uint32_t count = mRefCount;
		if (count > 1)
		{
			mRefCount = --count;
			return count;
		}

		delete this;
		return 0;
	}

	return 1;
}

uint32_t cRZCallbackThread::AddEvent(void (*callback)(void* context), void* context, uint32_t intervalMs, bool oneShot, bool isFixedInterval)
{
	if (mRunning)
	{
		cRZCriticalSectionHolder lock(mCriticalSection);

		tCallbackInfo info;
		info.mHandle = mNextHandle++;
		info.mCallback = callback;
		info.mContext = context;
		info.mOneShot = oneShot;
		info.mIntervalMs = intervalMs;
		info.mFixedInterval = isFixedInterval;

		if (mCallbacks.empty())
		{
			uint32_t elapsed = mTimer.GetElapsedTime();
			info.mDueTime = elapsed + intervalMs;

			if (info.mDueTime < elapsed)
			{
				info.mDueTime = -1;
			}

			mCallbacks.push_back(info);
			if (!mThread.IsValid())
			{
				mThread.Begin(this);
			}

			mThread.Resume();
		}
		else
		{
			info.mDueTime = mTimer.GetElapsedTime() + intervalMs;
			mCallbacks.push_back(info);
		}

		mThread.Wake();
		return info.mHandle;
	}

	return 0;
}

bool cRZCallbackThread::RemoveEvent(uint32_t timerHandle)
{
	if (!mRunning)
	{
		return false;
	}

	cRZCriticalSectionHolder lock(mCriticalSection);
	tCallbackList::iterator it = mCallbacks.begin();
	tCallbackList::iterator end = mCallbacks.end();

	while (it != end)
	{
		if (it->mHandle == timerHandle)
		{
			mCallbacks.erase(it);
			return true;
		}

		++it;
	}

	return false;
}

bool cRZCallbackThread::SetPriority(uint32_t priority)
{
	return mThread.SetPriority(priority);
}

uint32_t cRZCallbackThread::GetPriority()
{
	return mThread.GetPriority();
}

uint32_t cRZCallbackThread::GetThreadId()
{
	uint32_t threadId;
	mThread.GetThreadId(threadId);
	return threadId;
}

bool cRZCallbackThread::GetReferenceCountingEnabled()
{
	return mRefCountEnabled;
}

void cRZCallbackThread::SetReferenceCountingEnabled(bool enabled)
{
	mRefCountEnabled = enabled;
}

uint32_t cRZCallbackThread::StartFunction(cIGZThread* thread)
{
	tCallbackList readyCallbacks;
	if (!mRunning)
	{
		return 0;
	}

	while (mRunning)
	{
		while (!mCallbacks.empty())
		{
			if (!mRunning)
			{
				break;
			}

			mCriticalSection.Lock();

			tCallbackList::iterator it = mCallbacks.begin();
			uint32_t elapsed = mTimer.GetElapsedTime();
			uint32_t minDelta = -1;

			readyCallbacks.clear();
			while (it != mCallbacks.end())
			{
				if (it->mDueTime <= elapsed)
				{
					readyCallbacks.push_back(*it);
					if (it->mOneShot)
					{
						it = mCallbacks.erase(it);
						continue;
					}

					if (it->mFixedInterval)
					{
						it->mDueTime += it->mIntervalMs;
					}
					else
					{
						it->mDueTime = elapsed + it->mIntervalMs;
					}

					if (it->mDueTime < elapsed)
					{
						it->mDueTime = -1;
					}
				}

				uint32_t delta = it->mDueTime - elapsed;
				if (delta < minDelta)
				{
					minDelta = delta;
				}

				++it;
			}

			mCriticalSection.Unlock();

			for (tCallbackList::iterator readyIt = readyCallbacks.begin(); readyIt != readyCallbacks.end(); ++readyIt)
			{
				readyIt->mCallback(readyIt->mContext);
			}

			if (mCallbacks.empty())
			{
				break;
			}

			if (!mRunning)
			{
				break;
			}

			uint32_t timeSpent = mTimer.GetElapsedTime() - elapsed;
			if (timeSpent >= minDelta)
			{
				minDelta = 10;
			}
			else
			{
				minDelta -= timeSpent;
			}

			cRZThread::SleepCurrentThread(minDelta * 1000);
		}

		if (!mRunning)
		{
			break;
		}

		mThread.Suspend();
	}

	return 0;
}