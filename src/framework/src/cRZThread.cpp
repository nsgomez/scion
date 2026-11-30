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

// Bump WINVER so we get QueueUserAPC
#define WINVER        0x0400
#define _WIN32_WINNT  0x0400

#include <process.h>
#include <Windows.h>
#include "cIGZThreadStartable.h"
#include "cRZThread.h"
#include "ThreadPlatformData.h"

struct cRZThreadCallbackBox
{
	tfnGZThreadCallback mCallback;
	void* mContext;
	cRZThread* mThread;
	ThreadPlatformData* mPlatformThread;
};

struct cRZThreadStartableBox
{
	cIGZThreadStartable* mStartable;
	cRZThread* mThread;
	ThreadPlatformData* mPlatformThread;
};

cRZThread::cRZThread()
{
	mPlatformThread = new ThreadPlatformData();
	mPlatformThread->AddRef();
}

cRZThread::~cRZThread()
{
	mPlatformThread->Release();
}

uint32_t cRZThread::Release()
{
	delete this;
	return 0;
}

static uint32_t WINAPI cRZThread_StartableRunner(void* arg)
{
	cRZThreadStartableBox* box = static_cast<cRZThreadStartableBox*>(arg);

	cRZThread* thread = box->mThread;
	ThreadPlatformData* platformThread = box->mPlatformThread;
	cIGZThreadStartable* startable = box->mStartable;

	delete box;
	uint32_t exitCode = startable->StartFunction(thread);

	platformThread->mThreadId = 0;
	platformThread->mExitCode = exitCode;
	platformThread->Release();

	_endthreadex(exitCode);
	return exitCode;
}

bool cRZThread::Begin(cIGZThreadStartable* startable)
{
	ThreadPlatformData* platformThread = mPlatformThread;
	IsValid();

	if (platformThread->mHandle == 0)
	{
		cRZThreadStartableBox* box = new cRZThreadStartableBox();
		box->mStartable = startable;
		box->mThread = this;
		box->mPlatformThread = platformThread;

		platformThread->AddRef();

		uintptr_t handle = _beginthreadex(NULL, 0, cRZThread_StartableRunner, box, 0, reinterpret_cast<unsigned int*>(&platformThread->mThreadId));
		platformThread->mHandle = (HANDLE)handle;

		if (handle != 0)
		{
			return true;
		}

		platformThread->Release();
		delete box;
	}

	return false;
}

static uint32_t WINAPI cRZThread_CallbackRunner(void* arg)
{
	cRZThreadCallbackBox* box = static_cast<cRZThreadCallbackBox*>(arg);

	tfnGZThreadCallback callback = box->mCallback;
	ThreadPlatformData* platformThread = box->mPlatformThread;
	void* context = box->mContext;

	delete box;
	uint32_t exitCode = callback(context);

	platformThread->mThreadId = 0;
	platformThread->mExitCode = exitCode;
	platformThread->Release();

	_endthreadex(exitCode);
	return exitCode;
}

bool cRZThread::Begin(tfnGZThreadCallback callback, void* context)
{
	ThreadPlatformData* platformThread = mPlatformThread;
	IsValid();

	if (platformThread->mHandle == 0)
	{
		cRZThreadCallbackBox* box = new cRZThreadCallbackBox();
		box->mCallback = callback;
		box->mContext = context;
		box->mThread = this;
		box->mPlatformThread = platformThread;

		platformThread->AddRef();

		uintptr_t handle = _beginthreadex(NULL, 0, cRZThread_CallbackRunner, box, 0, reinterpret_cast<unsigned int*>(&platformThread->mThreadId));
		platformThread->mHandle = (HANDLE)handle;

		if (handle != 0)
		{
			return true;
		}

		platformThread->Release();
		delete box;
	}

	return false;
}

void cRZThread::End(uint32_t exitCode)
{
	ThreadPlatformData* platformThread = mPlatformThread;
	platformThread->mThreadId = 0;
	platformThread->mExitCode = exitCode;
	platformThread->Release();
	_endthreadex(exitCode);
}

void cRZThread::Suspend()
{
	if (mPlatformThread->mHandle != 0)
	{
		SuspendThread(mPlatformThread->mHandle);
	}
}

void cRZThread::Resume()
{
	if (mPlatformThread->mHandle != 0)
	{
		ResumeThread(mPlatformThread->mHandle);
	}
}

void cRZThread::Sleep(uint32_t microseconds)
{
	SleepEx(microseconds / 1000, TRUE /* bAlertable */);
}

static void WINAPI cRZThread_WakeUpApc(ULONG_PTR arg)
{
}

void cRZThread::Wake()
{
	if (mPlatformThread->mHandle != 0)
	{
		QueueUserAPC(cRZThread_WakeUpApc, mPlatformThread->mHandle, NULL);
	}
}

uint32_t cRZThread::Join(uint32_t timeoutMicroseconds)
{
	ThreadPlatformData* platformThread = mPlatformThread;
	uint32_t currentThread = GetCurrentThreadId();

	if (currentThread == platformThread->mThreadId)
	{
		return 0;
	}

	DWORD timeout = (timeoutMicroseconds == INFINITE) ? INFINITE : (timeoutMicroseconds / 1000);
	DWORD result = WaitForSingleObject(platformThread->mHandle, timeout);
	if (result != WAIT_FAILED)
	{
		return (result == WAIT_TIMEOUT) ? 2 : 1;
	}

	return 0;
}

uint32_t cRZThread::GetPriority()
{
	if (mPlatformThread->mHandle != 0)
	{
		DWORD priority = GetThreadPriority(mPlatformThread->mHandle);
		switch (priority)
		{
		case THREAD_PRIORITY_HIGHEST:      return kGZThreadPriority_Highest;
		case THREAD_PRIORITY_ABOVE_NORMAL: return kGZThreadPriority_AboveNormal;
		case THREAD_PRIORITY_BELOW_NORMAL: return kGZThreadPriority_BelowNormal;
		case THREAD_PRIORITY_LOWEST:       return kGZThreadPriority_Lowest;
		case THREAD_PRIORITY_IDLE:         return kGZThreadPriority_Idle;
		case THREAD_PRIORITY_NORMAL:       return kGZThreadPriority_Normal;
		default:
			return (priority != THREAD_PRIORITY_TIME_CRITICAL) ? kGZThreadPriority_Default : kGZThreadPriority_TimeCritical;
		}
	}

	if (mPlatformThread->mPriority != kGZThreadPriority_Invalid)
	{
		return mPlatformThread->mPriority;
	}

	return kGZThreadPriority_Default;
}

bool cRZThread::SetPriority(uint32_t priority)
{
	DWORD levels[7] = {
		THREAD_PRIORITY_IDLE,
		THREAD_PRIORITY_LOWEST,
		THREAD_PRIORITY_BELOW_NORMAL,
		THREAD_PRIORITY_NORMAL,
		THREAD_PRIORITY_ABOVE_NORMAL,
		THREAD_PRIORITY_HIGHEST,
		THREAD_PRIORITY_TIME_CRITICAL,
	};

	HANDLE handle = mPlatformThread->mHandle;
	DWORD result;

	if (handle != 0)
	{
		result = SetThreadPriority(handle, levels[priority]);
	}
	else
	{
		mPlatformThread->mPriority = priority;
		result = TRUE;
	}

	return result != FALSE;
}

bool cRZThread::IsValid()
{
	DWORD exitCode;
	ThreadPlatformData* platformThread = mPlatformThread;

	if (platformThread->mHandle != 0
		&& GetExitCodeThread(platformThread->mHandle, &exitCode) != 0)
	{
		if (exitCode == STILL_ACTIVE)
		{
			return true;
		}

		CloseHandle(platformThread->mHandle);
		platformThread->mHandle = 0;
	}

	return false;
}

#define MS_VC_EXCEPTION 0x406d1388
#define EXCEPTION_TYPE_THREAD_NAME 0x1000

bool cRZThread::SetThreadName(char const* name)
{
	ThreadPlatformData& platformThread = *mPlatformThread;
	if (platformThread.mThreadId != 0)
	{
		cRZString& threadName = platformThread.mThreadName;
		if (name != NULL)
		{
			threadName.assign(name);
		}
		else
		{
			threadName.clear();
		}

		struct THREADNAME_INFO
		{
			DWORD dwType;
			LPCSTR szName;
			DWORD dwThreadID;
			DWORD dwFlags;
		};

		THREADNAME_INFO info;
		info.dwType = EXCEPTION_TYPE_THREAD_NAME;
		info.szName = threadName.c_str();
		info.dwThreadID = platformThread.mThreadId;
		info.dwFlags = 0;

		__try {
			RaiseException(MS_VC_EXCEPTION, 0, sizeof(info) / sizeof(DWORD), reinterpret_cast<ULONG const*>(&info));
		}
		__except (EXCEPTION_CONTINUE_EXECUTION) {
		}

		return true;
	}

	return false;
}

bool cRZThread::GetExitStatus(uint32_t& exitCode)
{
	exitCode = mPlatformThread->mExitCode;
	return IsValid();
}

bool cRZThread::GetThreadId(uint32_t& threadId)
{
	threadId = mPlatformThread->mThreadId;
	return IsValid();
}

bool cRZThread::GetThreadHandle(uint32_t& handle)
{
	handle = (uint32_t)mPlatformThread->mHandle;
	return true;
}

void cRZThread::SleepCurrentThread(uint32_t microseconds)
{
	SleepEx(microseconds / 1000, TRUE);
}

void cRZThread::SuspendCurrentThread()
{
	SuspendThread(GetCurrentThread());
}

uint32_t cRZThread::SetCurrentThreadPriority(uint32_t priority)
{
	DWORD levels[7] = {
		THREAD_PRIORITY_IDLE,
		THREAD_PRIORITY_LOWEST,
		THREAD_PRIORITY_BELOW_NORMAL,
		THREAD_PRIORITY_NORMAL,
		THREAD_PRIORITY_ABOVE_NORMAL,
		THREAD_PRIORITY_HIGHEST,
		THREAD_PRIORITY_TIME_CRITICAL,
	};

	return SetThreadPriority(GetCurrentThread(), levels[priority]) != FALSE;
}

void cRZThread::CurrentThreadId(uint32_t& threadId)
{
	threadId = GetCurrentThreadId();
}