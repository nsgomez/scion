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
#include <stdint.h>

typedef uint32_t (__stdcall *tfnGZThreadCallback)(void* context);

enum GZThreadPriority
{
	kGZThreadPriority_Idle,
	kGZThreadPriority_Lowest,
	kGZThreadPriority_BelowNormal,
	kGZThreadPriority_Normal,
	kGZThreadPriority_AboveNormal,
	kGZThreadPriority_Highest,
	kGZThreadPriority_TimeCritical,

	kGZThreadPriority_Default = kGZThreadPriority_Normal,
	kGZThreadPriority_Invalid = 0x12345678,
};

class cIGZThreadStartable;

class cIGZThread
{
public:
	virtual uint32_t Release() = 0;

	virtual bool Begin(cIGZThreadStartable* startable) = 0;
	virtual bool Begin(tfnGZThreadCallback callback, void* context) = 0;
	virtual void End(uint32_t exitCode) = 0;

	virtual void Suspend() = 0;
	virtual void Resume() = 0;
	virtual void Sleep(uint32_t microseconds) = 0;
	virtual void Wake() = 0;
	virtual uint32_t Join(uint32_t timeoutMicroseconds) = 0;

	virtual uint32_t GetPriority() = 0;
	virtual bool SetPriority(uint32_t priority) = 0;

	virtual bool IsValid() = 0;

	virtual bool SetThreadName(char const* name) = 0;
};