/*
** Compiler launcher for VC6 builds: writes the header dependencies of a compile.
**
** Ninja learns which headers an object depends on from the compiler. Newer cl.exe
** prints them with /showIncludes; VC6's has no such switch, so CMake expects a
** gcc-style depfile next to the object (<object>.d), which VC6 never writes. Without
** it, a changed header rebuilds nothing.
**
**   vc6deps.exe <cl.exe> <arguments>
**
** runs the compile unchanged. When it succeeds, it follows the #include lines of the
** source and of the files forced in with /FI, resolves them as cl does against the
** directories of the including files and the /I directories, and writes every file
** found to <object>.d. Like CMake's own dependency scanner for makefiles, it ignores
** #if, so it may list a header that is not used (an unneeded rebuild at worst), and it
** skips #include lines that name a macro. VC6's own headers, found through the INCLUDE
** variable, are followed but left out of the list, as they never change.
**
** With VC6DEPS_UNIX set (a build driven from Linux, see docker/vc6/bin/cl), the depfile
** names the files by their Linux paths: without Wine's drive Z: and with the case each
** part of the path has on disk, as Linux file names are case-sensitive.
*/
#include <windows.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATH_LEN 1024
#define MAX_DIRS 128

#ifndef INVALID_FILE_ATTRIBUTES
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#endif

typedef struct {
	char *path;   /* full path */
	int parent;   /* index of the including file, -1 for the source and /FI files */
	int system;   /* below a directory of the INCLUDE variable */
} FileEntry;

static FileEntry *g_files = NULL;
static int g_numFiles = 0;
static int g_maxFiles = 0;

/* The /I directories, then those of the INCLUDE variable. */
static char *g_includeDirs[MAX_DIRS];
static int g_numIncludeDirs = 0;
static int g_firstSystemDir = MAX_DIRS;

/* Returns the end of the token at p, as CreateProcess splits a command line. */
static const char *token_end(const char *p)
{
	int quoted = 0;
	while (*p && (quoted || (*p != ' ' && *p != '\t'))) {
		if (*p == '"')
			quoted = !quoted;
		++p;
	}
	return p;
}

static const char *skip_blanks(const char *p)
{
	while (*p == ' ' || *p == '\t')
		++p;
	return p;
}

/* Copies a token without quotes into buf. */
static void unquote(const char *start, const char *end, char *buf, int size)
{
	int n = 0;
	for (; start < end && n < size - 1; ++start) {
		if (*start != '"')
			buf[n++] = *start;
	}
	buf[n] = 0;
}

static DWORD run(char *cmdline)
{
	STARTUPINFOA si;
	PROCESS_INFORMATION pi;
	DWORD code = 1;
	memset(&si, 0, sizeof(si));
	si.cb = sizeof(si);
	if (!CreateProcessA(NULL, cmdline, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) {
		fprintf(stderr, "vc6deps: cannot run %s\n", cmdline);
		return 1;
	}
	CloseHandle(pi.hThread);
	WaitForSingleObject(pi.hProcess, INFINITE);
	GetExitCodeProcess(pi.hProcess, &code);
	CloseHandle(pi.hProcess);
	return code;
}

/* Directory listings, read once each: under Wine every file system call is slow, and
** a header is looked for in many directories. */
typedef struct {
	char *dir;
	char **names;
	int count;
} DirListing;

static DirListing *g_dirs = NULL;
static int g_numDirs = 0;
static int g_maxDirs = 0;

static int compare_names(const void *a, const void *b)
{
	return _stricmp(*(const char *const *)a, *(const char *const *)b);
}

static const DirListing *list_dir(const char *dir)
{
	DirListing *listing;
	WIN32_FIND_DATAA data;
	HANDLE find;
	char pattern[MAX_PATH_LEN + 4];
	int max = 0;
	int i;
	for (i = 0; i < g_numDirs; ++i) {
		if (_stricmp(g_dirs[i].dir, dir) == 0)
			return &g_dirs[i];
	}
	if (g_numDirs == g_maxDirs) {
		g_maxDirs = g_maxDirs ? g_maxDirs * 2 : 64;
		g_dirs = (DirListing *)realloc(g_dirs, g_maxDirs * sizeof(DirListing));
	}
	listing = &g_dirs[g_numDirs++];
	listing->dir = _strdup(dir);
	listing->names = NULL;
	listing->count = 0;
	strcpy(pattern, dir);
	strcat(pattern, "\\*");
	find = FindFirstFileA(pattern, &data);
	if (find == INVALID_HANDLE_VALUE)
		return listing;
	do {
		/* Directories end in a backslash, so a header is never found as one. */
		int isDir = (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
		size_t len = strlen(data.cFileName);
		if (isDir && (strcmp(data.cFileName, ".") == 0 || strcmp(data.cFileName, "..") == 0))
			continue;
		if (listing->count == max) {
			max = max ? max * 2 : 64;
			listing->names = (char **)realloc(listing->names, max * sizeof(char *));
		}
		listing->names[listing->count] = (char *)malloc(len + 2);
		strcpy(listing->names[listing->count], data.cFileName);
		if (isDir)
			strcat(listing->names[listing->count], "\\");
		++listing->count;
	} while (FindNextFileA(find, &data));
	FindClose(find);
	qsort(listing->names, listing->count, sizeof(char *), compare_names);
	return listing;
}

/* Full path of dir\name if that file exists, else 0. */
static int resolve(const char *dir, const char *name, char *out)
{
	char joined[MAX_PATH_LEN * 2];
	char *filePart;
	const DirListing *listing;
	if (dir && *dir) {
		strcpy(joined, dir);
		if (joined[strlen(joined) - 1] != '\\' && joined[strlen(joined) - 1] != '/')
			strcat(joined, "\\");
		strcat(joined, name);
	} else {
		strcpy(joined, name);
	}
	if (GetFullPathNameA(joined, MAX_PATH_LEN, out, &filePart) == 0 || filePart == NULL
		|| filePart == out)
		return 0;
	filePart[-1] = 0;
	listing = list_dir(out);
	filePart[-1] = '\\';
	return bsearch(&filePart, listing->names, listing->count, sizeof(char *), compare_names) != NULL;
}

/* Gives each part of a full path (X:\dir\...\name) the case it has on disk. */
static void true_case(char *path)
{
	char *part = strchr(path, '\\');
	while (part) {
		char *next = strchr(part + 1, '\\');
		char key[MAX_PATH_LEN];
		const char *keyPtr = key;
		const DirListing *listing;
		char **found;
		size_t len = next ? (size_t)(next - part - 1) : strlen(part + 1);
		if (len == 0 || len + 2 > sizeof(key))
			return;
		memcpy(key, part + 1, len);
		key[len] = 0;
		if (next)
			strcat(key, "\\");
		*part = 0;
		listing = list_dir(path[0] ? path : "\\");
		*part = '\\';
		found = (char **)bsearch(&keyPtr, listing->names, listing->count, sizeof(char *), compare_names);
		if (found)
			memcpy(part + 1, *found, len);
		part = next;
	}
}

static void dir_of(const char *path, char *dir)
{
	char *slash;
	strcpy(dir, path);
	slash = strrchr(dir, '\\');
	if (!slash)
		slash = strrchr(dir, '/');
	if (slash)
		*slash = 0;
	else
		dir[0] = 0;
}

static void add_file(const char *path, int parent)
{
	int i;
	for (i = 0; i < g_numFiles; ++i) {
		if (_stricmp(g_files[i].path, path) == 0)
			return;
	}
	if (g_numFiles == g_maxFiles) {
		g_maxFiles = g_maxFiles ? g_maxFiles * 2 : 256;
		g_files = (FileEntry *)realloc(g_files, g_maxFiles * sizeof(FileEntry));
	}
	g_files[g_numFiles].path = _strdup(path);
	g_files[g_numFiles].parent = parent;
	g_files[g_numFiles].system = 0;
	for (i = g_firstSystemDir; i < g_numIncludeDirs; ++i) {
		size_t len = strlen(g_includeDirs[i]);
		if (_strnicmp(path, g_includeDirs[i], len) == 0 && (path[len] == '\\' || path[len] == '/'))
			g_files[g_numFiles].system = 1;
	}
	++g_numFiles;
}

/* cl's search order: "name" looks in the directories of the including files, from the
** innermost outwards, then in the /I directories; <name> only in the /I directories. */
static void include(int from, const char *name, int quoted)
{
	char dir[MAX_PATH_LEN];
	char found[MAX_PATH_LEN];
	int i;
	if (name[0] == '\\' || name[0] == '/' || (name[0] && name[1] == ':')) {
		if (resolve(NULL, name, found))
			add_file(found, from);
		return;
	}
	if (quoted) {
		for (i = from; i >= 0; i = g_files[i].parent) {
			dir_of(g_files[i].path, dir);
			if (resolve(dir, name, found)) {
				add_file(found, from);
				return;
			}
		}
	}
	for (i = 0; i < g_numIncludeDirs; ++i) {
		if (resolve(g_includeDirs[i], name, found)) {
			add_file(found, from);
			return;
		}
	}
}

static char *read_file(const char *path)
{
	FILE *f = fopen(path, "rb");
	long size;
	char *data;
	if (!f)
		return NULL;
	fseek(f, 0, SEEK_END);
	size = ftell(f);
	fseek(f, 0, SEEK_SET);
	data = (char *)malloc(size + 1);
	size = (long)fread(data, 1, size, f);
	data[size] = 0;
	fclose(f);
	return data;
}

/* Finds the #include lines of a file. */
static void scan(int index)
{
	char *data = read_file(g_files[index].path);
	char *p = data;
	char name[MAX_PATH_LEN];
	if (!data)
		return;
	while (*p) {
		char *q = p;
		while (*q == ' ' || *q == '\t')
			++q;
		if (*q == '#') {
			++q;
			while (*q == ' ' || *q == '\t')
				++q;
			if (strncmp(q, "include", 7) == 0) {
				q += 7;
				while (*q == ' ' || *q == '\t')
					++q;
				if (*q == '"' || *q == '<') {
					char close = (*q == '"') ? '"' : '>';
					int n = 0;
					for (++q; *q && *q != close && *q != '\n' && n < MAX_PATH_LEN - 1; ++q)
						name[n++] = *q;
					name[n] = 0;
					if (*q == close && n > 0)
						include(index, name, close == '"');
				}
			}
		}
		while (*p && *p != '\n')
			++p;
		if (*p)
			++p;
	}
	free(data);
}

static void write_escaped(FILE *f, const char *s)
{
	for (; *s; ++s) {
		if (*s == '\\')
			fputc('/', f);
		else if (*s == ' ' || *s == '#')
			fprintf(f, "\\%c", *s);
		else if (*s == '$')
			fputs("$$", f);
		else
			fputc(*s, f);
	}
}

int main(void)
{
	int unixPaths = getenv("VC6DEPS_UNIX") != NULL;
	char *cmdline = GetCommandLineA();
	const char *args = skip_blanks(token_end(skip_blanks(cmdline)));
	char *compile = _strdup(args);
	char object[MAX_PATH_LEN] = "";
	char source[MAX_PATH_LEN] = "";
	char token[MAX_PATH_LEN];
	char full[MAX_PATH_LEN];
	char *forced[MAX_DIRS];
	int numForced = 0;
	const char *p;
	DWORD code;
	FILE *f;
	int i;

	code = run(compile);
	if (code != 0)
		return (int)code;

	/* The options that matter: /Fo, /I, /FI and the source, the one argument that is
	** not an option. The first token is the compiler. */
	p = skip_blanks(token_end(args));
	while (*p) {
		const char *end = token_end(p);
		unquote(p, end, token, sizeof(token));
		if (token[0] == '@')
			return 0; /* response file: no dependencies rather than wrong ones */
		if (token[0] == '/' || token[0] == '-') {
			if (strncmp(token + 1, "Fo", 2) == 0)
				strcpy(object, token + 3);
			else if (strncmp(token + 1, "FI", 2) == 0 && numForced < MAX_DIRS)
				forced[numForced++] = _strdup(token + 3);
			else if (token[1] == 'I' && token[2] && g_numIncludeDirs < MAX_DIRS)
				g_includeDirs[g_numIncludeDirs++] = _strdup(token + 2);
		} else {
			strcpy(source, token);
		}
		p = skip_blanks(end);
	}
	if (object[0] == 0 || source[0] == 0)
		return 0;

	/* The INCLUDE directories, in the form GetFullPathName gives the files below them. */
	{
		char *include = getenv("INCLUDE");
		char *dir;
		char *filePart;
		g_firstSystemDir = g_numIncludeDirs;
		include = include ? _strdup(include) : NULL;
		for (dir = include ? strtok(include, ";") : NULL; dir && g_numIncludeDirs < MAX_DIRS;
			dir = strtok(NULL, ";")) {
			if (*dir && GetFullPathNameA(dir, MAX_PATH_LEN, full, &filePart) != 0) {
				size_t len = strlen(full);
				if (len > 0 && (full[len - 1] == '\\' || full[len - 1] == '/'))
					full[len - 1] = 0;
				g_includeDirs[g_numIncludeDirs++] = _strdup(full);
			}
		}
	}

	if (!resolve(NULL, source, full))
		return 0;
	add_file(full, -1);
	for (i = 0; i < numForced; ++i) {
		/* A forced include is found like "name" from the source. */
		int before = g_numFiles;
		include(0, forced[i], 1);
		if (g_numFiles > before)
			g_files[g_numFiles - 1].parent = -1;
	}
	for (i = 0; i < g_numFiles; ++i)
		scan(i);

	strcat(object, ".d");
	f = fopen(object, "w");
	if (!f) {
		fprintf(stderr, "vc6deps: cannot write %s\n", object);
		return 1;
	}
	object[strlen(object) - 2] = 0;
	write_escaped(f, object);
	fputs(":", f);
	for (i = 0; i < g_numFiles; ++i) {
		const char *path = g_files[i].path;
		if (g_files[i].system)
			continue;
		if (unixPaths) {
			true_case(g_files[i].path);
			if (toupper((unsigned char)path[0]) == 'Z' && path[1] == ':')
				path += 2;
		}
		fputs(" \\\n  ", f);
		write_escaped(f, path);
	}
	fputs("\n", f);
	fclose(f);
	return 0;
}
