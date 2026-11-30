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

#include "cRZPath.h"
#include "RZPathUtil.h"

cRZPath::cRZPath(cRZString const& path)
{
	SetPath(path);
}

bool cRZPath::SetPath(cRZString const& path)
{
	ResolvePath(mBuffer, path, NULL);
	Splitpath(mBuffer, &mDrive, &mDirectory, &mFilename, &mExtension);
	return true;
}

cRZString cRZPath::GetPath()
{
	SetBuffer(kRZPathComponent_All);
	return mBuffer;
}

cRZString cRZPath::GetDriveAndDirectory()
{
	SetBuffer(kRZPathComponent_Drive | kRZPathComponent_Directory);
	return mBuffer;
}

cRZString cRZPath::GetFileNameAndExtension()
{
	SetBuffer(kRZPathComponent_FileName | kRZPathComponent_Extension);
	return mBuffer;
}

cRZString& cRZPath::GetDrive()
{
	FixDriveString(mDrive);
	return mDrive;
}

cRZString& cRZPath::GetDirectory()
{
	FixDirectoryString(mDirectory);
	return mDirectory;
}

cRZString& cRZPath::GetFileName()
{
	return mFilename;
}

cRZString& cRZPath::GetExtension()
{
	FixExtensionString(mExtension);
	return mExtension;
}

cRZString& cRZPath::FileName()
{
	if (mFilename.empty() && !mBuffer.empty())
	{
		Splitpath(mBuffer, NULL, NULL, &mFilename, NULL);
	}

	return mFilename;
}

bool cRZPath::SetFileName(cRZString const& filename, bool treatAsPathString)
{
	if (filename != mFilename)
	{
		if (treatAsPathString)
		{
			Splitpath(filename, NULL, NULL, &mFilename, NULL);
		}
		else
		{
			mFilename = filename;
		}
	}

	return true;
}

bool cRZPath::SetExtension(cRZString const& extension, bool treatAsPathString)
{
	if (extension != GetExtension())
	{
		if (treatAsPathString)
		{
			Splitpath(extension, NULL, NULL, NULL, &mExtension);
		}
		else
		{
			mExtension = extension;
			FixExtensionString(mExtension);
		}
	}

	return true;
}

void cRZPath::SetBuffer(uint8_t flags)
{
	mBuffer.clear();

	if (flags & kRZPathComponent_Drive)
	{
		mBuffer += GetDrive();
	}

	if (flags & kRZPathComponent_Directory)
	{
		mBuffer += GetDirectory();
	}

	if (flags & kRZPathComponent_FileName)
	{
		mBuffer += GetFileName();
	}

	if (flags & kRZPathComponent_Extension)
	{
		mBuffer += GetExtension();
	}
}

void cRZPath::FixDriveString(cRZString& drive)
{
	if (!drive.empty())
	{
		if (drive.size() != 2)
		{
			drive.resize(2);
		}

		if (!isalpha(drive[0]))
		{
			drive[0] = 'C';
		}

		drive[1] = ':';
	}
}

void cRZPath::FixDirectoryString(cRZString& directory)
{
	if (!directory.empty())
	{
		if (!IsPathSeparator(directory[0]))
		{
			directory.insert(0, "\\");
		}

		if (!IsPathSeparator(directory[directory.size() - 1]))
		{
			directory += "\\";
		}
	}
}

void cRZPath::FixExtensionString(cRZString& extension)
{
	if (!extension.empty() && extension[0] != '.')
	{
		extension.insert(0u, 1, '.');
	}
}