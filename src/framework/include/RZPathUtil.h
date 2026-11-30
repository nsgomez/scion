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

#pragma once
#include <stdint.h>

class cRZString;

extern bool IsPathSeparator(char c);

extern char* Fullpath(char* dest, char const* path, uint32_t maxLength, char const* drive);
extern char* Fullpath(char* dest, char const* path, uint32_t maxLength);
extern bool Fullpath(cRZString& dest, cRZString const& path, cRZString const* drive);
extern bool Fullpath(cRZString& dest, cRZString const& path);

extern bool ResolvePath(cRZString& dest, cRZString const& path, cRZString const* defaultPath);

extern void Splitpath(char const* path, char* drive, char* directory, char* filename, char* extension);
extern void Splitpath(cRZString const& path, cRZString* drive, cRZString* directory, cRZString* filename, cRZString* extension);