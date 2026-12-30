/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2026 Stephan Vedder
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

// SDL3LocalFileSystem.cpp ////////////////////////////////////////////////////
// The files on disk (as Win32LocalFileSystem). The game names them as on Windows: '\' or '/'
// between the folders, in any case. On Unix osPath() turns such a name into the path of the
// file on disk.
///////////////////////////////////////////////////////////////////////////////

#include "SDL3Device/Common/SDL3LocalFileSystem.h"

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_time.h>

#include <algorithm>
#include <string>
#include <vector>

#include "Common/AsciiString.h"
#include "Common/GameMemory.h"
#include "SDL3Device/Common/SDL3LocalFile.h"

namespace
{

// The entries of a folder, read with SDL_EnumerateDirectory.
struct FolderEntries
{
	std::vector<std::string> files;
	std::vector<std::string> folders;
};

SDL_EnumerationResult SDLCALL collectEntry(void *userdata, const char *dirname, const char *fname)
{
	if (strcmp(fname, ".") == 0 || strcmp(fname, "..") == 0)
		return SDL_ENUM_CONTINUE;

	std::string path(dirname);
	path += fname;
	SDL_PathInfo info;
	if (!SDL_GetPathInfo(path.c_str(), &info))
		return SDL_ENUM_CONTINUE;

	FolderEntries *entries = static_cast<FolderEntries *>(userdata);
	if (info.type == SDL_PATHTYPE_FILE)
		entries->files.push_back(fname);
	else if (info.type == SDL_PATHTYPE_DIRECTORY)
		entries->folders.push_back(fname);
	return SDL_ENUM_CONTINUE;
}

#ifdef _UNIX
// Looks for an entry of a folder by name, ignoring case.
struct EntrySearch
{
	const char *name;
	std::string found;
};

SDL_EnumerationResult SDLCALL findEntryNoCase(void *userdata, const char *dirname, const char *fname)
{
	EntrySearch *search = static_cast<EntrySearch *>(userdata);
	if (SDL_strcasecmp(fname, search->name) == 0) {
		search->found = fname;
		return SDL_ENUM_SUCCESS;
	}
	return SDL_ENUM_CONTINUE;
}
#endif

}  // namespace

SDL3LocalFileSystem::SDL3LocalFileSystem() : LocalFileSystem()
{
}

SDL3LocalFileSystem::~SDL3LocalFileSystem()
{
}

AsciiString SDL3LocalFileSystem::osPath(const AsciiString& name)
{
#ifdef _UNIX
	std::string path(name.str());
	std::replace(path.begin(), path.end(), '\\', '/');
	if (path.empty() || SDL_GetPathInfo(path.c_str(), NULL))
		return AsciiString(path.c_str());

	// look for each part in its folder, ignoring case
	std::string resolved;
	size_t start = 0;
	if (path[0] == '/') {
		resolved = "/";
		start = 1;
	}
	while (start < path.size()) {
		size_t end = path.find('/', start);
		if (end == std::string::npos)
			end = path.size();

		if (end > start) {
			std::string part = path.substr(start, end - start);
			std::string candidate = resolved + part;
			if (!SDL_GetPathInfo(candidate.c_str(), NULL)) {
				EntrySearch search;
				search.name = part.c_str();
				SDL_EnumerateDirectory(resolved.empty() ? "." : resolved.c_str(), findEntryNoCase, &search);
				if (!search.found.empty())
					candidate = resolved + search.found;
			}
			resolved = candidate;
		}

		if (end < path.size())
			resolved += '/';
		start = end + 1;
	}
	return AsciiString(resolved.c_str());
#else
	return name;
#endif
}

Bool SDL3LocalFileSystem::matchesWildcard(const char *name, const char *pattern)
{
	// FindFirstFile: "*.*" also matches names without a dot
	if (strcmp(pattern, "*.*") == 0)
		pattern = "*";

	const char *starPattern = NULL;
	const char *starName = NULL;
	while (*name) {
		if (*pattern == '*') {
			starPattern = ++pattern;
			starName = name;
		} else if (*pattern != 0 && (*pattern == '?' || SDL_tolower((unsigned char)*pattern) == SDL_tolower((unsigned char)*name))) {
			++pattern;
			++name;
		} else if (starPattern != NULL) {
			// let the last * take one more character
			pattern = starPattern;
			name = ++starName;
		} else {
			return FALSE;
		}
	}
	while (*pattern == '*')
		++pattern;
	return *pattern == 0;
}

File * SDL3LocalFileSystem::openFile(const Char *filename, Int access /* = 0 */)
{
	// sanity check
	if (filename == NULL || filename[0] == 0) {
		return NULL;
	}

	AsciiString path = osPath(AsciiString(filename));

	if (access & File::WRITE) {
		// if opening the file for writing, we need to make sure the directory is there
		// before we try to create the file.
		std::string folder(path.str());
		size_t separator = folder.find_last_of("\\/");
		if (separator != std::string::npos && separator > 0) {
			folder.resize(separator);
			SDL_CreateDirectory(folder.c_str());
		}
	}

	SDL3LocalFile *file = newInstance( SDL3LocalFile );
	if (file->open(path.str(), access) == FALSE) {
		file->close();
		file->deleteInstance();
		file = NULL;
	} else {
		file->deleteOnClose();
	}

	return file;
}

void SDL3LocalFileSystem::update()
{
}

void SDL3LocalFileSystem::init()
{
}

void SDL3LocalFileSystem::reset()
{
}

Bool SDL3LocalFileSystem::doesFileExist(const Char *filename) const
{
	if (filename == NULL || filename[0] == 0) {
		return FALSE;
	}

	// as _access(): files and folders
	return SDL_GetPathInfo(osPath(AsciiString(filename)).str(), NULL) ? TRUE : FALSE;
}

void SDL3LocalFileSystem::getFileListInDirectory(const AsciiString& currentDirectory, const AsciiString& originalDirectory, const AsciiString& searchName, FilenameList & filenameList, Bool searchSubdirectories) const
{
	AsciiString directory;
	directory = originalDirectory;
	directory.concat(currentDirectory);

	AsciiString osDirectory = osPath(directory);
	FolderEntries entries;
	SDL_EnumerateDirectory(osDirectory.isEmpty() ? "." : osDirectory.str(), collectEntry, &entries);

	// the names as Win32LocalFileSystem gives them: the folders as the caller wrote them, then
	// the name on disk
	for (size_t i = 0; i < entries.files.size(); ++i) {
		if (matchesWildcard(entries.files[i].c_str(), searchName.str())) {
			AsciiString newFilename;
			newFilename = directory;
			newFilename.concat(entries.files[i].c_str());
			filenameList.insert(newFilename);
		}
	}

	if (searchSubdirectories) {
		for (size_t i = 0; i < entries.folders.size(); ++i) {
			AsciiString tempsearchstr;
			tempsearchstr.concat(currentDirectory);
			tempsearchstr.concat(entries.folders[i].c_str());
			tempsearchstr.concat('\\');

			// recursively add files in subdirectories if required.
			getFileListInDirectory(tempsearchstr, originalDirectory, searchName, filenameList, searchSubdirectories);
		}
	}
}

Bool SDL3LocalFileSystem::getFileInfo(const AsciiString& filename, FileInfo *fileInfo) const
{
	SDL_PathInfo info;
	if (fileInfo == NULL || !SDL_GetPathInfo(osPath(filename).str(), &info)) {
		return FALSE;
	}

	// the time stamp as a FILETIME, as Win32LocalFileSystem gives it
	Uint32 timestampLow = 0;
	Uint32 timestampHigh = 0;
	SDL_TimeToWindows(info.modify_time, &timestampLow, &timestampHigh);
	fileInfo->timestampHigh = (Int)timestampHigh;
	fileInfo->timestampLow = (Int)timestampLow;
	fileInfo->sizeHigh = (Int)(info.size >> 32);
	fileInfo->sizeLow = (Int)(info.size & 0xFFFFFFFF);

	return TRUE;
}

Bool SDL3LocalFileSystem::createDirectory(AsciiString directory)
{
	if ((directory.getLength() > 0) && (directory.getLength() < _MAX_DIR)) {
		AsciiString path = osPath(directory);
		// as CreateDirectory(): FALSE if it is there already
		if (SDL_GetPathInfo(path.str(), NULL))
			return FALSE;
		return SDL_CreateDirectory(path.str()) ? TRUE : FALSE;
	}
	return FALSE;
}
