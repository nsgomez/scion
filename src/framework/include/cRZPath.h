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
#include "cRZString.h"

enum RZPathComponents
{
	kRZPathComponent_Drive     = 0x1,
	kRZPathComponent_Directory = 0x2,
	kRZPathComponent_FileName  = 0x4,
	kRZPathComponent_Extension = 0x8,
	kRZPathComponent_All       = 0xf,
};

class cRZPath
{
public:
	cRZPath(cRZString const& path);

public:
	bool SetPath(cRZString const& path);

	cRZString GetPath();
	cRZString GetDriveAndDirectory();
	cRZString GetFileNameAndExtension();

	cRZString& GetDrive();
	cRZString& GetDirectory();
	cRZString& GetFileName();
	cRZString& GetExtension();

	cRZString& FileName();

	bool SetFileName(cRZString const& filename, bool treatAsPathString);
	bool SetExtension(cRZString const& extension, bool treatAsPathString);

	void SetBuffer(uint8_t flags);

	void FixDriveString(cRZString& drive);
	void FixDirectoryString(cRZString& directory);
	void FixExtensionString(cRZString& extension);

private:
	cRZString mDrive;
	cRZString mDirectory;
	cRZString mFilename;
	cRZString mExtension;
	cRZString mBuffer;
};