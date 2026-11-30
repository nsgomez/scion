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
#include "cIGZUnknown.h"

static const GZIID GZIID_cIGZCallbackThread = 0x276C77C8;

class cIGZCallbackThread : public cIGZUnknown
{
public:
	virtual uint32_t AddEvent(void (*callback)(void* context), void* context, uint32_t intervalMs, bool oneShot, bool isFixedInterval) = 0;
	virtual bool RemoveEvent(uint32_t timerHandle) = 0;

	virtual bool SetPriority(uint32_t priority) = 0;
	virtual uint32_t GetPriority() = 0;

	virtual uint32_t GetThreadId() = 0;
};