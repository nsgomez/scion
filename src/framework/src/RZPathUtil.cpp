/*
 *  Scion - an open-source implementation of the Maxis GZCOM/RZCOM framework
 *  Copyright (C) 2025  Nelson Gomez (nsgomez) <nelson@ngomez.me>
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

#include <direct.h>
#include <Windows.h>
#include "cRZFile.h"
#include "cRZString.h"
#include "RZPathUtil.h"

static const size_t kSplitPathBufferSize = 256;
static const size_t kMaxPathComponentLength = kSplitPathBufferSize - 1;

static const size_t kMaxCombinedPathLength = MAX_PATH * 2;
static const size_t kFullPathBufferSize = kMaxCombinedPathLength + 4 /* for drive */;

bool IsPathSeparator(char c)
{
	return c == '\\' || c == '/';
}

char* Fullpath(char* dest, char const* path, uint32_t maxLength, char const* drive)
{
	char buffer[kFullPathBufferSize];
	bool addSeparator = false;

	char* readPtr = buffer;
	char* writePtr = buffer;

	int count = 0;
	int ch;

	if (path == NULL)
	{
		return NULL;
	}

	while (*drive != '\0')
	{
		*writePtr++ = *drive++;
		count++;

		if (count >= kMaxCombinedPathLength + 1)
		{
			return NULL;
		}
	}

	if (writePtr > buffer && !IsPathSeparator(writePtr[-1]))
	{
		*writePtr++ = '\\';
	}

	count = writePtr - buffer;
	count += strlen(path);

	if (count >= kMaxCombinedPathLength + 1)
	{
		return NULL;
	}

	strcpy(writePtr, path);
	if (count > 0 && IsPathSeparator(buffer[count - 1]))
	{
		addSeparator = true;
	}

	readPtr = buffer;
	writePtr = buffer;

	for (;;)
	{
		ch = *readPtr++;
		if (ch != '\0' && !IsPathSeparator((char)ch))
		{
			*writePtr++ = ch;
			continue;
		}

		if (&writePtr[-2] >= buffer && writePtr[-1] == '.' && IsPathSeparator(writePtr[-2]))
		{
			writePtr -= 2;
		}
		else if (&writePtr[-3] >= buffer && writePtr[-1] == '.' && writePtr[-2] == '.' && IsPathSeparator(writePtr[-3]))
		{
			writePtr -= 3;
			if (writePtr[-1] == ':')
			{
				return NULL;
			}

			while (writePtr > buffer && !IsPathSeparator(*--writePtr)) { /* intentionally blank */ }

			if (writePtr == buffer)
			{
				// FUTURE: this is what the game does but backing up behind the buffer seems unsound
				writePtr--;
				if (!IsPathSeparator(*writePtr))
				{
					return NULL;
				}
			}
		}

		if (ch == '\0')
		{
			break;
		}

		*writePtr++ = (char)ch;
	}

	if (IsPathSeparator(writePtr[-1]))
	{
		writePtr--;
	}

	if (writePtr[-1] == ':')
	{
		*writePtr++ = '\\';
	}

	*writePtr = '\0';
	count = strlen(buffer);

	if (addSeparator)
	{
		buffer[count++] = '\\';
		buffer[count] = '\0';
	}

	count++;

	if (dest != NULL)
	{
		if (count > maxLength)
		{
			return NULL;
		}
	}
	else
	{
		dest = reinterpret_cast<char*>(malloc(count));
	}

	strcpy(dest, buffer);
	return dest;
}

char* Fullpath(char* dest, char const* path, uint32_t maxLength)
{
	char driveBuffer[kFullPathBufferSize];
	char const* it = path;
	char ch = *it;
	uint32_t driveNumber;

	if (ch == '\0')
	{
		driveNumber = _getdrive();
		if (driveNumber != 0)
		{
			ch = (char)('@' + driveNumber);
		}
		else
		{
			ch = 'C';
		}
	}
	else if (it[1] != '\0' && IsPathSeparator(ch) && IsPathSeparator(it[1]))
	{
		driveBuffer[0] = '\\';
		driveBuffer[1] = '\\';
		driveBuffer[2] = '\0';

		it += 2;
	}
	else if (it[1] != '\0' && it[1] == ':' && isalpha(ch))
	{
		if (ch >= 'a')
		{
			ch = (char)(ch - 0x20);
		}

		driveNumber = ch - '@';
		it += 2;
	}
	else
	{
		driveNumber = _getdrive();
		if (driveNumber != 0)
		{
			ch = (char)('@' + driveNumber);
		}
		else
		{
			ch = 'C';
		}
	}

	if (IsPathSeparator(*it))
	{
		driveBuffer[0] = ch;
		driveBuffer[1] = ':';
		driveBuffer[2] = '\\';
		driveBuffer[3] = '\0';

		it++;
	}
	else
	{
		if (_getdcwd(driveNumber, driveBuffer, kMaxCombinedPathLength + 1) == NULL)
		{
			return NULL;
		}

		char* end = driveBuffer + strlen(driveBuffer);
		if (!IsPathSeparator(end[-1]))
		{
			end[0] = '\\';
			end[1] = '\0';
		}
	}

	return Fullpath(dest, it, maxLength, driveBuffer);
}

bool Fullpath(cRZString& dest, cRZString const& path, cRZString const* drive)
{
	char buffer[kFullPathBufferSize];
	char const* drivePrefix;

	if (drive != NULL)
	{
		drivePrefix = drive->c_str();
	}
	else
	{
		drivePrefix = "";
	}

	if (Fullpath(buffer, path.c_str(), kMaxCombinedPathLength, drivePrefix) != NULL)
	{
		cRZString resolvedPath(buffer);
		dest = resolvedPath;
		return true;
	}

	return false;
}

bool Fullpath(cRZString& dest, cRZString const& path)
{
	char buffer[kFullPathBufferSize];

	if (Fullpath(buffer, path.c_str(), kMaxCombinedPathLength) != NULL)
	{
		cRZString resolvedPath(buffer);
		dest = resolvedPath;
		return true;
	}

	return false;
}

bool ResolvePath(cRZString& dest, cRZString const& path, cRZString const* drive)
{
	if (cRZFile::IsFullPath(path))
	{
		dest = path;
		return true;
	}

	if (drive != NULL)
	{
		return Fullpath(dest, path, drive);
	}

	return Fullpath(dest, path);
}

void Splitpath(char const* path, char* drive, char* directory, char* filename, char* extension)
{
	char const* lastDot = NULL;

	if (strlen(path) >= 1 && path[1] == ':')
	{
		if (drive != NULL)
		{
			strncpy(drive, path, 2);
			drive[2] = '\0';
		}

		path++;
		path++;
	}
	else if (drive != NULL)
	{
		drive[0] = '\0';
	}

	char const* filenameStart = NULL;
	char ch = *path;
	char const* it = path;

	while (ch != '\0')
	{
		if (IsPathSeparator(ch))
		{
			filenameStart = it + 1;
		}
		else if (ch == '.')
		{
			lastDot = it;
		}

		ch = *++it;
	}

	if (filenameStart != NULL)
	{
		if (directory != NULL)
		{
			size_t dirLength = filenameStart - path;
			if (dirLength >= kMaxPathComponentLength)
			{
				dirLength = kMaxPathComponentLength;
			}

			strncpy(directory, path, dirLength);
			directory[dirLength] = '\0';
		}

		path = filenameStart;
	}
	else if (directory != NULL)
	{
		directory[0] = '\0';
	}

	if (lastDot != NULL && lastDot >= path)
	{
		if (filename != NULL)
		{
			size_t filenameLength = lastDot - path;
			if (filenameLength >= kMaxPathComponentLength)
			{
				filenameLength = kMaxPathComponentLength;
			}

			strncpy(filename, path, filenameLength);
			filename[filenameLength] = '\0';
		}

		if (extension != NULL)
		{
			size_t extensionLength = it - lastDot;
			if (extensionLength >= kMaxPathComponentLength)
			{
				extensionLength = kMaxPathComponentLength;
			}

			strncpy(extension, lastDot, extensionLength);
			extension[extensionLength] = '\0';
		}
	}
	else
	{
		if (filename != NULL)
		{
			size_t filenameLength = it - path;
			if (filenameLength >= kMaxPathComponentLength)
			{
				filenameLength = kMaxPathComponentLength;
			}

			strncpy(filename, path, filenameLength);
			filename[filenameLength] = '\0';
		}

		if (extension != NULL)
		{
			extension[0] = '\0';
		}
	}
}

void Splitpath(cRZString const& path, cRZString* drive, cRZString* directory, cRZString* filename, cRZString* extension)
{
	char driveBuffer[4];
	char directoryBuffer[kSplitPathBufferSize];
	char filenameBuffer[kSplitPathBufferSize];
	char extensionBuffer[kSplitPathBufferSize];

	Splitpath(path.c_str(), driveBuffer, directoryBuffer, filenameBuffer, extensionBuffer);

	if (drive != NULL)
	{
		*drive = cRZString(driveBuffer);
	}

	if (directory != NULL)
	{
		*directory = cRZString(directoryBuffer);
	}

	if (filename != NULL)
	{
		*filename = cRZString(filenameBuffer);
	}

	if (extension != NULL)
	{
		*extension = cRZString(extensionBuffer);
	}
}