/*
** Stand-in for EA's BYTEmark based Benchmark.lib, whose sources were not released.
** W3DShaderManager::testMinimumRequirements() only calls it when the CPU is unknown
** to GameLOD, to pick a detail preset. Report zero so the game falls back to its
** defaults instead of reading garbage.
*/
#include "benchmark.h"

int RunBenchmark(int argc, char *argv[], float *floatResult, float *intResult, float *memResult)
{
	(void)argc;
	(void)argv;
	if (floatResult) *floatResult = 0.0f;
	if (intResult) *intResult = 0.0f;
	if (memResult) *memResult = 0.0f;
	return 0;
}
