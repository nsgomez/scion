/*
 *  Scion - an open-source implementation of the Maxis GZCOM/RZCOM framework
 *  Copyright (C) 2024  Nelson Gomez (nsgomez) <nelson@ngomez.me>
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
#include <stdint.h>
#include "cIGZThread.h"

struct ThreadPlatformData;

class cRZThread : public cIGZThread
{
public:
	cRZThread();
	virtual ~cRZThread();

public:
	virtual uint32_t Release();

	virtual bool Begin(cIGZThreadStartable* startable);
	virtual bool Begin(tfnGZThreadCallback callback, void* context);
	virtual void End(uint32_t exitCode);

	virtual void Suspend();
	virtual void Resume();
	virtual void Sleep(uint32_t microseconds);
	virtual void Wake();
	virtual uint32_t Join(uint32_t timeoutMicroseconds);

	virtual uint32_t GetPriority();
	virtual bool SetPriority(uint32_t priority);

	virtual bool IsValid();

	virtual bool SetThreadName(char const* name);

public:
	virtual bool GetExitStatus(uint32_t& exitCode);
	virtual bool GetThreadId(uint32_t& threadId);
	virtual bool GetThreadHandle(uint32_t& handle);

public:
	static void SleepCurrentThread(uint32_t microseconds);
	static void SuspendCurrentThread();
	static uint32_t SetCurrentThreadPriority(uint32_t priority);
	static void CurrentThreadId(uint32_t& threadId);

protected:
	ThreadPlatformData* mPlatformThread;
};