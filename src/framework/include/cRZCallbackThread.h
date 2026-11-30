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

#pragma once
#include <vector>
#include "cIGZCallbackThread.h"
#include "cIGZThreadStartable.h"
#include "cRZCriticalSection.h"
#include "cRZThread.h"
#include "cRZTimer.h"

class cRZCallbackThread : public cIGZCallbackThread, public cIGZThreadStartable
{
public:
	cRZCallbackThread();
	virtual ~cRZCallbackThread();

public:
	virtual bool QueryInterface(GZIID iid, void** outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

public:
	virtual uint32_t AddEvent(void (*callback)(void* context), void* context, uint32_t intervalMs, bool oneShot, bool isFixedInterval);
	virtual bool RemoveEvent(uint32_t timerHandle);

	virtual bool SetPriority(uint32_t priority);
	virtual uint32_t GetPriority();

	virtual uint32_t GetThreadId();

public:
	virtual uint32_t StartFunction(cIGZThread* thread);

public:
	bool GetReferenceCountingEnabled();
	void SetReferenceCountingEnabled(bool enabled);

protected:
	struct tCallbackInfo
	{
		uint32_t mHandle;
		void (*mCallback)(void* context);
		void* mContext;
		bool mOneShot;
		uint32_t mIntervalMs;
		uint32_t mDueTime;
		bool mFixedInterval;
	};

	typedef std::vector<tCallbackInfo> tCallbackList;

protected:
	bool mRunning;
	bool mRefCountEnabled;
	uint32_t mRefCount;
	tCallbackList mCallbacks;
	cRZTimer mTimer;
	cRZThread mThread;
	uint32_t mNextHandle;
	cRZCriticalSection mCriticalSection;
	uint32_t mUnused;
};