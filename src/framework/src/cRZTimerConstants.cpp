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

#include <stdint.h>
#include <Windows.h>
#include "cRZTimerConstants.h"

static const float kMinutesPerSecond = 1.0f / 60.0f;
static const float kMillisecondsPerSecond = 1000.0f;
static const float kMicrosecondsPerSecond = kMillisecondsPerSecond * 1000.0f;
static const float kNanosecondsPerSecond = kMicrosecondsPerSecond * 1000.0f;

static LARGE_INTEGER sTicksPerSecond;
static LARGE_INTEGER sCyclesPerSecond;

cRZTimerConstants sTimerConstants;

__forceinline uint64_t rdtsc()
{
	uint32_t lo, hi;
	__asm
	{
		cpuid // barrier to prevent the CPU from reordering rdtsc
		rdtsc
		mov lo, eax
		mov hi, edx
	}

	return (((uint64_t)hi) << 32) | lo;
}

void cRZTimerConstants::MeasureFrequency(LARGE_INTEGER* tickFreqOut, LARGE_INTEGER* cycleFreqOut)
{
	cycleFreqOut->QuadPart = 0;

	// Try to measure timings using the ratio of the CPU timestamp counter to the OS performance counter.
	for (int i = 0; i < 5; i++)
	{
		LARGE_INTEGER ticks;
		QueryPerformanceCounter(&ticks);

		// FUTURE: use intrinsics instead of inline assembly
		LONGLONG cycles;
		rdtsc(reinterpret_cast<uint64_t*>(&cycles));

		double ratio = (double)cycles / (double)ticks.QuadPart;
		if (ratio > 0.98 && ratio < 1.02)
		{
			QueryPerformanceFrequency(cycleFreqOut);
			break;
		}
	}

	// If we didn't get a plausible result, measure the CPU TSC over a 0.33sec interval.
	if (cycleFreqOut->QuadPart == 0)
	{
		LARGE_INTEGER freq;
		QueryPerformanceFrequency(&freq);

		LARGE_INTEGER ticks1;
		QueryPerformanceCounter(&ticks1);

		LONGLONG cycles1;
		rdtsc(reinterpret_cast<uint64_t*>(&cycles1));

		LARGE_INTEGER ticks2;
		LONGLONG cycles2;
		double elapsed;

		do
		{
			SleepEx(100, TRUE);
			QueryPerformanceCounter(&ticks2);
			rdtsc(reinterpret_cast<uint64_t*>(&cycles2));
			elapsed = (double)(ticks2.QuadPart - ticks1.QuadPart) / (double)freq.QuadPart;
		}
		while (elapsed < 0.33);

		LONGLONG cycles = cycles2 - cycles1;
		cycleFreqOut->QuadPart = (LONGLONG)((double)cycles / elapsed);
	}

	QueryPerformanceFrequency(tickFreqOut);
}

cRZTimerConstants::cRZTimerConstants()
{
	// Set the process to realtime priority to prevent timings from being messed up by the OS scheduler.
	HANDLE process = GetCurrentProcess();
	DWORD originalPrioClass = GetPriorityClass(process);

	HANDLE thread = GetCurrentThread();
	int originalThreadPrio = GetThreadPriority(thread);

	SetPriorityClass(process, REALTIME_PRIORITY_CLASS);
	SetThreadPriority(thread, THREAD_PRIORITY_TIME_CRITICAL);

	MeasureFrequency(&sTicksPerSecond, &sCyclesPerSecond);

	SetPriorityClass(process, originalPrioClass);
	SetThreadPriority(thread, originalThreadPrio);

	// Calculate tick rates
	sTimerConstants.minutesPerTick = (1.0f / sTicksPerSecond.QuadPart) * kMinutesPerSecond;
	sTimerConstants.secondsPerTick = 1.0f / sTicksPerSecond.QuadPart;
	sTimerConstants.millisecondsPerTick = (1.0f / sTicksPerSecond.QuadPart) * kMillisecondsPerSecond;
	sTimerConstants.microsecondsPerTick = (1.0f / sTicksPerSecond.QuadPart) * kMicrosecondsPerSecond;
	sTimerConstants.nanosecondsPerTick = (1.0f / sTicksPerSecond.QuadPart) * kNanosecondsPerSecond;

	sTimerConstants.ticksPerNanosecond = 1.0f / sTimerConstants.nanosecondsPerTick;
	sTimerConstants.ticksPerMicrosecond = 1.0f / sTimerConstants.microsecondsPerTick;
	sTimerConstants.ticksPerMillisecond = 1.0f / sTimerConstants.millisecondsPerTick;
	sTimerConstants.ticksPerSecond = 1.0f / sTimerConstants.secondsPerTick;
	sTimerConstants.ticksPerMinute = 1.0f / sTimerConstants.minutesPerTick;

	// Measure overhead in ticks
	uint64_t minTicks = 0xFFFFFFFFFFFFFFFFULL;
	for (int i = 0; i < 8; i++)
	{
		LARGE_INTEGER tick1, tick2;
		QueryPerformanceCounter(&tick1);
		QueryPerformanceCounter(&tick2);

		uint64_t delta = tick2.QuadPart - tick1.QuadPart;
		if (minTicks > delta)
		{
			minTicks = delta;
		}
	}

	sTimerConstants.overheadTicks = minTicks;

	// Calculate cycle rates
	sTimerConstants.minutesPerCycle = (1.0f / sCyclesPerSecond.QuadPart) * kMinutesPerSecond;
	sTimerConstants.secondsPerCycle = 1.0f / sCyclesPerSecond.QuadPart;
	sTimerConstants.millisecondsPerCycle = (1.0f / sCyclesPerSecond.QuadPart) * kMillisecondsPerSecond;
	sTimerConstants.microsecondsPerCycle = (1.0f / sCyclesPerSecond.QuadPart) * kMicrosecondsPerSecond;
	sTimerConstants.nanosecondsPerCycle = (1.0f / sCyclesPerSecond.QuadPart) * kNanosecondsPerSecond;

	sTimerConstants.cyclesPerNanosecond = 1.0f / sTimerConstants.nanosecondsPerCycle;
	sTimerConstants.cyclesPerMicrosecond = 1.0f / sTimerConstants.microsecondsPerCycle;
	sTimerConstants.cyclesPerMillisecond = 1.0f / sTimerConstants.millisecondsPerCycle;
	sTimerConstants.cyclesPerSecond = 1.0f / sTimerConstants.secondsPerCycle;
	sTimerConstants.cyclesPerMinute = 1.0f / sTimerConstants.minutesPerCycle;

	// Measure overhead in cycles
	uint64_t minCycles = 0xFFFFFFFFFFFFFFFFULL;
	for (int i = 0; i < 8; i++)
	{
		uint64_t cycle1, cycle2;
		rdtsc(&cycle1);
		rdtsc(&cycle2);

		if (minCycles > cycle2 - cycle1)
		{
			minCycles = cycle2 - cycle1;
		}
	}

	sTimerConstants.overheadCycles = minCycles;
}