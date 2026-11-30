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
#include "CriticalSectionPlatformData.h"

class CriticalSectionInitializer
{
public:
	CriticalSectionInitializer();
	~CriticalSectionInitializer();
};

CriticalSectionInitializer gCriticalSectionInitializer;
TryEnterCriticalSection_t gTryEnterCriticalSection;
static HMODULE gKernel32Module;

CriticalSectionPlatformData::CriticalSectionPlatformData() : 
	mLockCount(0)
{
	memset(&mCriticalSection, 0, sizeof(mCriticalSection));
}

CriticalSectionInitializer::CriticalSectionInitializer()
{
	uint32_t version = GetVersion();
	if (version >= 0x80000000
		&& LOBYTE(LOWORD(version)) <= 4
		&& HIBYTE(LOWORD(version)) < 1)
	{
		return;
	}

	gKernel32Module = LoadLibrary("Kernel32.dll");
	if (gKernel32Module == 0)
	{
		return;
	}

	gTryEnterCriticalSection = reinterpret_cast<TryEnterCriticalSection_t>(GetProcAddress(gKernel32Module, "TryEnterCriticalSection"));
}

CriticalSectionInitializer::~CriticalSectionInitializer()
{
	if (gKernel32Module != 0)
	{
		FreeLibrary(gKernel32Module);
	}
}