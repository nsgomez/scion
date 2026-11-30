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
#include "W32FileHelpers.h"

typedef BOOL (WINAPI *pfnFindNextFileW)(HANDLE hFindFile, LPWIN32_FIND_DATAW lpFindFileData);
typedef BOOL (WINAPI *pfnCreateDirectoryW)(LPCWSTR lpPathName, LPSECURITY_ATTRIBUTES lpSecurityAttributes);
typedef BOOL (WINAPI *pfnRemoveDirectoryW)(LPCWSTR lpPathName);
typedef DWORD (WINAPI *pfnGetWindowsDirectoryW)(LPWSTR lpBuffer, UINT uSize);
typedef HRESULT (WINAPI *pfnSHGetFolderPathW)(HWND hwnd, int csidl, HANDLE hToken, DWORD dwFlags, LPWSTR pszPath);

struct W32DirectoryHelpers
{
public:
	W32DirectoryHelpers();

public:
	pfnMoveFileExW MoveFileExW;
	pfnFindFirstFileW FindFirstFileW;
	pfnFindNextFileW FindNextFileW;
	pfnCreateDirectoryW CreateDirectoryW;
	pfnRemoveDirectoryW RemoveDirectoryW;
	pfnGetWindowsDirectoryW GetWindowsDirectoryW;
	pfnSHGetFolderPathW SHGetFolderPathW;

public:
	bool mInitialized;
};

extern W32DirectoryHelpers gW32DirectoryHelpers;