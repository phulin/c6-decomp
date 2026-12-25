#pragma once

#include <cstdint>

extern "C" {
void* GetCurrentThread_Win32();
std::uint32_t SetThreadIdealProcessor(void* thread, std::uint32_t processor);
int SetThreadPriority(void* thread, int priority);
void ASL_OnCreateThread(const char* name);
}
