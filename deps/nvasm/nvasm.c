/*
** Stand-in for NVIDIA's NVASM shader assembler, which EA could not release.
** GameEngineDevice.dsp runs "nvasm -d <input> <output>" to turn the DirectX 8
** vertex/pixel shader assembly (*.nvv, *.nvp) into the raw token streams the game
** loads from Run\Shaders (*.vso, *.pso). D3DX8's assembler (static d3dx8.lib from
** the minimal DX8 SDK) produces the same token stream format.
**
** NVASM ran the C preprocessor first; D3DX8 has none. The shaders only use
** "#define NAME VALUE" and #ifdef/#ifndef/#else/#endif, which are handled here
** (object-like macros, whole-word substitution).
*/
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <d3dx8core.h>

#define MAX_DEFINES 64

static char *g_names[MAX_DEFINES];
static char *g_values[MAX_DEFINES];
static int g_numDefines = 0;

/* #if nesting: g_active[i] is true when the lines in level i are emitted. */
#define MAX_NESTING 16
static int g_active[MAX_NESTING + 1] = { 1 };
static int g_taken[MAX_NESTING + 1];
static int g_depth = 0;

static int isIdent(int c) { return isalnum(c) || c == '_'; }

static char *dupRange(const char *b, const char *e)
{
	char *s = (char *)malloc(e - b + 1);
	memcpy(s, b, e - b);
	s[e - b] = 0;
	return s;
}

/* Returns 0 on success; appends the preprocessed form of one line to out. */
static int preprocessLine(const char *file, int lineNo, const char *line, char *out)
{
	const char *p = line;
	while (*p == ' ' || *p == '\t') ++p;
	if (*p == '#') {
		const char *nb, *ne, *vb, *ve;
		int ifdef = strncmp(p, "#ifdef", 6) == 0, ifndef = strncmp(p, "#ifndef", 7) == 0;
		if (ifdef || ifndef) {
			int i, defined = 0;
			p += ifdef ? 6 : 7;
			while (*p == ' ' || *p == '\t') ++p;
			nb = p;
			while (isIdent((unsigned char)*p)) ++p;
			for (i = 0; i < g_numDefines; ++i) {
				if ((int)strlen(g_names[i]) == p - nb && strncmp(g_names[i], nb, p - nb) == 0) defined = 1;
			}
			if (g_depth == MAX_NESTING) {
				fprintf(stderr, "%s(%d) : error: #if nesting too deep\n", file, lineNo);
				return 1;
			}
			++g_depth;
			g_taken[g_depth] = (ifdef ? defined : !defined);
			g_active[g_depth] = g_active[g_depth - 1] && g_taken[g_depth];
			strcat(out, "\n");
			return 0;
		}
		if (strncmp(p, "#else", 5) == 0 || strncmp(p, "#endif", 6) == 0) {
			if (g_depth == 0) {
				fprintf(stderr, "%s(%d) : error: #else/#endif without #if\n", file, lineNo);
				return 1;
			}
			if (p[2] == 'l') g_active[g_depth] = g_active[g_depth - 1] && !g_taken[g_depth];
			else --g_depth;
			strcat(out, "\n");
			return 0;
		}
		if (!g_active[g_depth]) {
			strcat(out, "\n");
			return 0;
		}
		if (strncmp(p, "#define", 7) != 0 || !isspace((unsigned char)p[7])) {
			fprintf(stderr, "%s(%d) : error: unsupported preprocessor directive\n", file, lineNo);
			return 1;
		}
		p += 7;
		while (*p == ' ' || *p == '\t') ++p;
		nb = p;
		while (isIdent((unsigned char)*p)) ++p;
		ne = p;
		while (*p == ' ' || *p == '\t') ++p;
		vb = p;
		ve = p + strlen(p);
		while (ve > vb && isspace((unsigned char)ve[-1])) --ve;
		if (ne == nb || g_numDefines == MAX_DEFINES) {
			fprintf(stderr, "%s(%d) : error: bad #define\n", file, lineNo);
			return 1;
		}
		g_names[g_numDefines] = dupRange(nb, ne);
		g_values[g_numDefines] = dupRange(vb, ve);
		++g_numDefines;
		strcat(out, "\n"); /* keep line numbers in assembler errors */
		return 0;
	}
	if (!g_active[g_depth]) {
		strcat(out, "\n");
		return 0;
	}
	/* Substitute defined identifiers outside comments. */
	for (p = line; *p; ) {
		if (*p == ';' || (p[0] == '/' && p[1] == '/')) {
			strcat(out, p);
			return 0;
		}
		if (isIdent((unsigned char)*p) && (p == line || !isIdent((unsigned char)p[-1]))) {
			const char *b = p;
			int i, len;
			while (isIdent((unsigned char)*p)) ++p;
			len = (int)(p - b);
			for (i = 0; i < g_numDefines; ++i) {
				if ((int)strlen(g_names[i]) == len && strncmp(g_names[i], b, len) == 0) break;
			}
			if (i < g_numDefines) strcat(out, g_values[i]);
			else strncat(out, b, len);
		} else {
			strncat(out, p, 1);
			++p;
		}
	}
	return 0;
}

int main(int argc, char *argv[])
{
	const char *in = NULL, *out = NULL;
	LPD3DXBUFFER code = NULL, errors = NULL;
	HRESULT hr;
	FILE *fp;
	int i;

	for (i = 1; i < argc; ++i) {
		if (argv[i][0] == '-') continue; /* -d etc.: NVASM output-format options */
		if (!in) in = argv[i];
		else if (!out) out = argv[i];
	}
	if (!in || !out) {
		fprintf(stderr, "usage: nvasm [-d] <input.nvv|.nvp> <output.vso|.pso>\n");
		return 1;
	}

	{
		/* Read and preprocess the whole source. */
		FILE *src = fopen(in, "rb");
		char line[1024];
		char *text;
		long size;
		int lineNo = 0;
		if (!src) {
			fprintf(stderr, "%s: error: cannot open\n", in);
			return 1;
		}
		fseek(src, 0, SEEK_END);
		size = ftell(src);
		fseek(src, 0, SEEK_SET);
		text = (char *)calloc(1, size * 4 + 1024); /* substitutions only grow it modestly */
		while (fgets(line, sizeof(line), src)) {
			++lineNo;
			if (preprocessLine(in, lineNo, line, text)) {
				fclose(src);
				return 2;
			}
		}
		fclose(src);
		hr = D3DXAssembleShader(text, (UINT)strlen(text), 0, NULL, &code, &errors);
		free(text);
	}
	if (errors) {
		fprintf(stderr, "%s", (const char *)errors->GetBufferPointer());
		errors->Release();
	}
	if (FAILED(hr) || !code) {
		fprintf(stderr, "%s: error: failed to assemble shader (hr=0x%08lx)\n", in, (unsigned long)hr);
		return 2;
	}

	fp = fopen(out, "wb");
	if (!fp) {
		fprintf(stderr, "%s: error: cannot write\n", out);
		code->Release();
		return 3;
	}
	fwrite(code->GetBufferPointer(), 1, code->GetBufferSize(), fp);
	fclose(fp);
	code->Release();
	return 0;
}
