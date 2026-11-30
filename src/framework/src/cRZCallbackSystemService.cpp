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

#include "cRZCallbackSystemService.h"
#include "cRZCallbackThread.h"

cRZCallbackSystemService::cRZCallbackSystemService() :
	cRZSystemService(RZSRVID_cRZCallbackSystemService, 2999999),
	mCallbackThread(NULL)
{
	mCallbackThread = new cRZCallbackThread();
	mCallbackThread->SetReferenceCountingEnabled(true);
	mCallbackThread->AddRef();
}

cRZCallbackSystemService::~cRZCallbackSystemService()
{
	if (mCallbackThread->GetReferenceCountingEnabled())
	{
		mCallbackThread->Release();
	}
	else if (mCallbackThread != NULL)
	{
		delete mCallbackThread;
	}

	mCallbackThread = NULL;
}

bool cRZCallbackSystemService::QueryInterface(GZIID iid, void** outPtr)
{
	switch (iid)
	{
	case GZIID_cIGZCallbackSystemService:
		*outPtr = static_cast<cIGZCallbackSystemService*>(this);
		AddRef();
		return true;

	case GZIID_cIGZSystemService:
		*outPtr = static_cast<cIGZSystemService*>(this);
		AddRef();
		return true;

	case GZIID_cIGZUnknown:
		*outPtr = static_cast<cIGZUnknown*>(static_cast<cIGZCallbackSystemService*>(this));
		AddRef();
		return true;

	default:
		break;
	}

	return false;
}

uint32_t cRZCallbackSystemService::AddRef()
{
	return cRZUnknown::AddRef();
}

uint32_t cRZCallbackSystemService::Release()
{
	return cRZUnknown::Release();
}

cIGZCallbackThread* cRZCallbackSystemService::AsIGZCallbackThread()
{
	return mCallbackThread;
}