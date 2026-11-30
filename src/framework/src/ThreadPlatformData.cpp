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

#include "cIGZThread.h"
#include "cRZCriticalSectionHolder.h"
#include "ThreadPlatformData.h"

ThreadPlatformData::ThreadPlatformData() :
	mExitCode(0),
	mHandle(0),
	mThreadId(0),
	mPriority(kGZThreadPriority_Invalid),
	mRefCount(0)
{
}

ThreadPlatformData::~ThreadPlatformData()
{
	if (mHandle != 0)
	{
		CloseHandle(mHandle);
	}
}

uint32_t ThreadPlatformData::AddRef()
{
	cRZCriticalSectionHolder holder(mCriticalSection);
	return ++mRefCount;
}

uint32_t ThreadPlatformData::Release()
{
	uint32_t result;
	mCriticalSection.Lock();

	if (mRefCount > 1)
	{
		result = --mRefCount;
		mCriticalSection.Unlock();
	}
	else
	{
		mCriticalSection.Unlock();
		delete this;
		result = 0;
	}

	return result;
}