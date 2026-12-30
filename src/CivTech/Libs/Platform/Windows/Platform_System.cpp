#include "CivTech/Libs/Platform/Windows/Platform_System.h"
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace Platform {

// Windows XP2 0x993550 resolves exports of the main executable.
__declspec(noinline) HostFunction GetProcAddress(const char* name) {
    return reinterpret_cast<HostFunction>(::GetProcAddress(::GetModuleHandleA(nullptr), name));
}

void SwitchThread() {
    ::SwitchToThread();
}

} // namespace Platform
