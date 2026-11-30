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
#include "cRZDirectory.h"
#include "cRZFile.h"
#include "RZFindFileUtil.h"
#include "RZPathUtil.h"
#include "RZStringUtil.h"
#include "W32DirectoryHelpers.h"

static char const* kszCurrentDirName = ".";
static char const* kszParentDirName = "..";
static char const* kszMatchAllFilter = "*";

cRZDirectory::cRZDirectory(cRZString const& path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir) :
	mDirEntries(),
	mEntryCount(0),
	mPath(path),
	mEntryFilter(kszMatchAllFilter),
	mIncludeCurrentDotDir(includeCurrentDotDir),
	mIncludeParentDotDir(includeParentDotDir)
{
	MakeSurePathEndsWithSeparator();
	if (readDirEntriesImmediately)
	{
		ReadDirectoryEntries();
	}
}

bool cRZDirectory::ChangeDirectory(cRZString const& path, bool readDirEntriesImmediately)
{
	mPath = path;

	MakeSurePathEndsWithSeparator();
	if (readDirEntriesImmediately)
	{
		ReadDirectoryEntries();
	}

	return true;
}

uint32_t cRZDirectory::GetDirectoryEntryCount(void)
{
	return mEntryCount;
}

cRZDirectoryEntry* cRZDirectory::GetNthEntry(uint32_t index)
{
	std::list<cRZDirectoryEntry>::iterator it = mDirEntries.begin();
	uint32_t i = 0;

	while (i < mEntryCount)
	{
		if (i == index)
		{
			return &*it;
		}

		it++;
		i++;
	}

	return NULL;
}

bool cRZDirectory::ReadDirectoryDirectoryEntriesIntoStringList(std::list<cRZString>& list, uint32_t flags)
{
	return ReadDirectorySpecificEntriesIntoStringList(list, (flags & 3) | RZDirectoryEntryFilterDirectory);
}

bool cRZDirectory::ReadDirectoryFileEntriesIntoStringList(std::list<cRZString>& list)
{
	return ReadDirectorySpecificEntriesIntoStringList(list, RZDirectoryEntryFilterFile);
}

bool cRZDirectory::ReadDirectoryFileEntriesIntoStringListRecursive(cRZString const& path, std::list<cRZString>& list, bool includeFirstLevelFiles)
{
	static int32_t sRecursionCounter = 0;

	std::list<cRZString> dirList;
	std::list<cRZString> fileList;
	cRZString newDirPath;
	cRZString savedFilter;

	newDirPath.reserve(MAX_PATH);
	sRecursionCounter++;

	ChangeDirectory(path, true /* readDirEntriesImmediately */);

	if (includeFirstLevelFiles || sRecursionCounter > 1)
	{
		ReadDirectorySpecificEntriesIntoStringList(fileList, RZDirectoryEntryFilterFile);

		std::list<cRZString>::iterator it = fileList.begin();
		while (it != fileList.end())
		{
			cRZString filePath(path);
			if (filePath.size() == 0 || !IsPathSeparator(filePath[filePath.size() - 1]))
			{
				filePath += '\\';
			}

			filePath += *it;
			list.push_back(filePath);
			it++;
		}
	}

	savedFilter = mEntryFilter;
	mEntryFilter = cRZString(kszMatchAllFilter);
	ReadDirectoryDirectoryEntriesIntoStringList(dirList, 0 /* flags */);
	mEntryFilter = savedFilter;

	std::list<cRZString>::iterator it = dirList.begin();
	while (it != dirList.end())
	{
		newDirPath = path + (*it);
		newDirPath += '\\';
		ReadDirectoryFileEntriesIntoStringListRecursive(newDirPath, list, includeFirstLevelFiles);
		it++;
	}

	sRecursionCounter--;
	return true;
}

void cRZDirectory::SetNewDirectoryEntryFilter(cRZString const& filter, bool readDirEntriesImmediately)
{
	mEntryFilter = filter;
	if (mEntryFilter.empty())
	{
		mEntryFilter = cRZString(kszMatchAllFilter);
	}

	if (readDirEntriesImmediately)
	{
		ReadDirectoryEntries();
	}
}

void cRZDirectory::AlphabetizeEntryList(std::list<cRZString>& list)
{
	list.sort();
}

bool cRZDirectory::CreateDirectoryA(cRZString const& path)
{
	std::list<cRZString> dirsCreated;
	cRZString tmpPath(path);
	cRZString iteratedPath;
	uint32_t offset = 0;

	if (tmpPath.size() == 0)
	{
		return false;
	}

	if (!IsPathSeparator(tmpPath[tmpPath.size() - 1]))
	{
		tmpPath += '\\';
	}

	uint32_t pathLen = tmpPath.size();
	if (pathLen > 2
		&& tmpPath[0] == '\\'
		&& tmpPath[1] == '\\'
		&& tmpPath[2] != '\\')
	{
		uint32_t separatorCount = 0;
		while (offset < pathLen && separatorCount < 3)
		{
			if (tmpPath[offset] == '\\')
			{
				separatorCount++;
			}

			iteratedPath += tmpPath[offset];
			offset++;
		}
	}

	for (; offset < pathLen; offset++)
	{
		iteratedPath += tmpPath[offset];
		if (IsPathSeparator(tmpPath[offset]) && !DoesDirectoryExist(iteratedPath))
		{
			if (gW32DirectoryHelpers.CreateDirectoryW != NULL && gW32DirectoryHelpers.RemoveDirectoryW != NULL)
			{
				if (gW32DirectoryHelpers.CreateDirectoryW(&RZStringToUTF16(iteratedPath)[0], NULL) == FALSE)
				{
					for (std::list<cRZString>::iterator it = dirsCreated.begin(); it != dirsCreated.end(); it++)
					{
						std::vector<wchar_t> dirToRemove = RZStringToUTF16(*it);
						gW32DirectoryHelpers.RemoveDirectoryW(&dirToRemove[0]);
					}

					return false;
				}

				dirsCreated.push_back(iteratedPath);
			}
			else
			{
				cRZString ansiPath;
				ConvertStringEncoding(iteratedPath, ansiPath, kGZCodePageSystem);

				if (mkdir(iteratedPath.c_str()) != 0)
				{
					for (std::list<cRZString>::iterator it = dirsCreated.begin(); it != dirsCreated.end(); it++)
					{
						rmdir(it->c_str());
					}

					return false;
				}

				dirsCreated.push_back(ansiPath);
			}
		}
	}

	return true;
}

bool cRZDirectory::DoesAnyEntryExistThatMatchesPattern(cRZString const& pattern)
{
	RZFileFindData* result = RZFileFindFirst(pattern);
	if (result != NULL)
	{
		RZFileFindFinish(result);
		return true;
	}

	return false;
}

bool cRZDirectory::DoesDirectoryExist(cRZString const& path)
{
	cRZString pattern(path);
	if (pattern.size() == 0 || !IsPathSeparator(pattern[pattern.size() - 1]))
	{
		pattern += '\\';
	}

	pattern += kszMatchAllFilter;
	return DoesAnyEntryExistThatMatchesPattern(pattern);
}

bool cRZDirectory::RemoveDirectoryA(cRZString const& path, bool recursive)
{
	cRZString tmpPath(path);
	if (tmpPath.size() == 0 || !IsPathSeparator(tmpPath[tmpPath.size() - 1]))
	{
		tmpPath += '\\';
	}

	cRZString ansiPath;
	bool succeeded;

	if (gW32DirectoryHelpers.RemoveDirectoryW != NULL)
	{
		succeeded = gW32DirectoryHelpers.RemoveDirectoryW(&RZStringToUTF16(tmpPath)[0]) != FALSE;
	}
	else
	{
		ConvertStringEncoding(tmpPath, ansiPath, kGZCodePageSystem);
		succeeded = ::RemoveDirectory(ansiPath.c_str()) != FALSE;
	}

	if (!succeeded && recursive)
	{
		DWORD lastError = GetLastError();
		if (lastError != ERROR_FILE_NOT_FOUND
			&& lastError != ERROR_PATH_NOT_FOUND
			&& DoesDirectoryExist(tmpPath)
			&& lastError != ERROR_WRITE_PROTECT)
		{
			cRZDirectory tmpDir(tmpPath, false /* readDirEntriesImmediately */, false /* includeCurrentDotDir */, false /* includeParentDotDir */);
			succeeded = true;

			if (succeeded)
			{
				std::list<cRZString> dirEntries;
				if (tmpDir.ReadDirectorySpecificEntriesIntoStringList(dirEntries, RZDirectoryEntryFilterDirectory))
				{
					std::list<cRZString>::iterator it = dirEntries.begin();
					while (it != dirEntries.end())
					{
						cRZString entryPath(tmpPath + (*it));
						succeeded = RemoveDirectoryA(entryPath, true /* recursive */);

						if (!succeeded)
						{
							break;
						}

						it++;
					}
				}
			}

			if (succeeded)
			{
				std::list<cRZString> fileEntries;
				if (tmpDir.ReadDirectorySpecificEntriesIntoStringList(fileEntries, RZDirectoryEntryFilterFile))
				{
					std::list<cRZString>::iterator it = fileEntries.begin();
					while (it != fileEntries.end())
					{
						cRZString entryPath(tmpPath + (*it));
						succeeded = cRZFile::Remove(entryPath);

						if (!succeeded)
						{
							break;
						}

						it++;
					}
				}
			}

			if (succeeded)
			{
				if (gW32DirectoryHelpers.RemoveDirectoryW != NULL)
				{
					succeeded = gW32DirectoryHelpers.RemoveDirectoryW(&RZStringToUTF16(tmpPath)[0]) != FALSE;
				}
				else
				{
					succeeded = ::RemoveDirectory(ansiPath.c_str()) != FALSE;
				}
			}
		}
	}

	return succeeded;
}

bool cRZDirectory::SplitDirectoryPath(cRZString const& path, cRZString&, cRZString&)
{
	// TODO
	return false;
}

bool cRZDirectory::DoesDirectoryListContainEntry(cRZString const& name)
{
	for (std::list<cRZDirectoryEntry>::iterator it = mDirEntries.begin(); it != mDirEntries.end(); it++)
	{
		if (it->name == name)
		{
			return true;
		}
	}

	return false;
}

void cRZDirectory::MakeSurePathEndsWithSeparator(void)
{
	uint32_t pathLen = mPath.size();
	char end = '\0';

	if (pathLen != 0)
	{
		end = mPath[pathLen - 1];
	}

	if (!IsPathSeparator(end))
	{
		mPath += '\\';
	}
}

bool cRZDirectory::ReadDirectoryEntries(void)
{
	cRZString fullFilter(mPath + mEntryFilter);
	cRZDirectoryEntry entry;

	bool foundCurrentDotDir = false;
	bool foundParentDotDir = false;

	mDirEntries.clear();
	mEntryCount = 0;

	RZFileFindData* findData = RZFileFindFirst(fullFilter);
	if (findData == NULL)
	{
		return false;
	}

	entry.parent = this;
	do
	{
		entry.name = findData->name;
		if (findData->isDirectory)
		{
			entry.flags = RZDirectoryEntryFilterDirectory;
			if (!foundParentDotDir && entry.name == kszParentDirName)
			{
				foundParentDotDir = true;
				if (!mIncludeParentDotDir)
				{
					continue;
				}
			}

			if (!foundCurrentDotDir && entry.name == kszCurrentDirName)
			{
				foundCurrentDotDir = true;
				if (!mIncludeCurrentDotDir)
				{
					continue;
				}
			}
		}
		else
		{
			entry.flags = RZDirectoryEntryFilterFile;
		}

		mDirEntries.push_back(entry);
		mEntryCount++;
	}
	while (RZFileFindNext(findData));
	RZFileFindFinish(findData);

	if (mIncludeCurrentDotDir && !foundCurrentDotDir && mEntryFilter == kszMatchAllFilter)
	{
		cRZString name(kszCurrentDirName);
		if (!DoesDirectoryListContainEntry(name))
		{
			entry.name = name;
			entry.flags = RZDirectoryEntryFilterDirectory;

			mDirEntries.push_front(entry);
			mEntryCount++;
		}
	}

	if (mIncludeParentDotDir && !foundParentDotDir && mEntryFilter == kszMatchAllFilter)
	{
		cRZString name(kszParentDirName);
		if (!DoesDirectoryListContainEntry(name))
		{
			entry.name = name;
			entry.flags = RZDirectoryEntryFilterDirectory;

			mDirEntries.push_front(entry);
			mEntryCount++;
		}
	}

	return true;
}

bool cRZDirectory::ReadDirectorySpecificEntriesIntoStringList(std::list<cRZString>& list, uint32_t flags)
{
	cRZString fullFilter = mPath + mEntryFilter;
	cRZDirectoryEntry entry;

	bool foundCurrentDotDir = false;
	bool foundParentDotDir = false;

	RZFileFindData* findData = RZFileFindFirst(fullFilter);
	if (findData == NULL)
	{
		return false;
	}
 
	do
	{
		if (findData->isDirectory)
		{
			if (flags & RZDirectoryEntryFilterDirectory)
			{
				if (!foundParentDotDir && findData->name == kszParentDirName)
				{
					foundParentDotDir = true;
					if (flags & RZDirectoryEntryFilterParentDir)
					{
						list.push_back(findData->name);
					}
				}
				else if (!foundCurrentDotDir && findData->name == kszCurrentDirName)
				{
					foundCurrentDotDir = true;
					if (flags & RZDirectoryEntryFilterCurrentDir)
					{
						list.push_back(findData->name);
					}
				}
				else
				{
					list.push_back(findData->name);
				}
			}
		}
		else if (flags & RZDirectoryEntryFilterFile)
		{
			list.push_back(findData->name);
		}
	}
	while (RZFileFindNext(findData));
	RZFileFindFinish(findData);

	if ((flags & RZDirectoryEntryFilterCurrentDir) != 0
		&& !foundCurrentDotDir
		&& mEntryFilter == kszMatchAllFilter)
	{
		list.push_front(cRZString(kszCurrentDirName));
	}

	if ((flags & RZDirectoryEntryFilterParentDir) != 0
		&& !foundParentDotDir
		&& mEntryFilter == kszMatchAllFilter)
	{
		list.push_front(cRZString(kszParentDirName));
	}

	return true;
}