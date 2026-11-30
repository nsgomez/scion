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

#include "W32DirectoryHelpers.h"

W32DirectoryHelpers::W32DirectoryHelpers()
{
	if ((int)GetVersion() < 0)
	{
		this->MoveFileExW = NULL;
		this->FindFirstFileW = NULL;
		this->FindNextFileW = NULL;
		this->CreateDirectoryW = NULL;
		this->RemoveDirectoryW = NULL;
		this->GetWindowsDirectoryW = NULL;
		this->SHGetFolderPathW = NULL;
		this->mInitialized = false;
	}
	else
	{
		HMODULE hKernel32 = GetModuleHandle("kernel32.dll");
		HMODULE hShell32 = GetModuleHandle("shell32.dll");
		this->MoveFileExW = reinterpret_cast<pfnMoveFileExW>(GetProcAddress(hKernel32, "MoveFileExW"));
		this->FindFirstFileW = reinterpret_cast<pfnFindFirstFileW>(GetProcAddress(hKernel32, "FindFirstFileW"));
		this->FindNextFileW = reinterpret_cast<pfnFindNextFileW>(GetProcAddress(hKernel32, "FindNextFileW"));
		this->CreateDirectoryW = reinterpret_cast<pfnCreateDirectoryW>(GetProcAddress(hKernel32, "CreateDirectoryW"));
		this->RemoveDirectoryW = reinterpret_cast<pfnRemoveDirectoryW>(GetProcAddress(hKernel32, "RemoveDirectoryW"));
		this->GetWindowsDirectoryW = reinterpret_cast<pfnGetWindowsDirectoryW>(GetProcAddress(hKernel32, "GetWindowsDirectoryW"));
		this->SHGetFolderPathW = reinterpret_cast<pfnSHGetFolderPathW>(GetProcAddress(hShell32, "SHGetFolderPathW"));
		this->mInitialized = true;
	}
}

W32DirectoryHelpers gW32DirectoryHelpers;