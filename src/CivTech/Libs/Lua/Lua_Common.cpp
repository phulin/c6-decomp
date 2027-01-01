#include "CivTech/Libs/Lua/Lua_Common.h"
#include "CivTech/Libs/Platform/Windows/Platform_CriticalSection.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include <cstdarg>
#include <cstddef>

namespace Platform {
void dprintf(const char* format, ...);
int vsnprintf(char* text, std::size_t size, const char* format, va_list arguments);
} // namespace Platform

namespace Lua {

Platform::CriticalSection ms_CriticalSection;

// Whether references may be used from any Lua state, because all share one registry.
class SharedLuaRegistry {
    static bool sm_bAllowed;

public:
    // Linux Civ6 VA 0x3bf36f0
    static bool Get() { return sm_bAllowed; }
};

bool SharedLuaRegistry::sm_bAllowed;

namespace Details {

using ErrorHandler = fastdelegate::FastDelegate1<const char*, void>;

// Linux Civ6 VA 0x3bf0ce0
void DefaultErrorHandler(const char* message) { Platform::dprintf("Lua Error: %s\n", message); }

struct ErrorHandlerHolder {
    // Linux Civ6 VA 0x3bf3640
    static ErrorHandler& Get() {
        static ErrorHandler kHandler(&DefaultErrorHandler);
        return kHandler;
    }
};

// Linux Civ6 VA 0x3bf0dd0
void Error(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char message[2048];
    Platform::vsnprintf(message, sizeof(message), format, arguments);
    ErrorHandlerHolder::Get()(message);
}

// Linux Civ6 VA 0x3bf2420
void LockAccess() { ms_CriticalSection.Enter(); }

// Linux Civ6 VA 0x3bf2460
void UnlockAccess() { ms_CriticalSection.Leave(); }

// The host also adds the script's call stack to the message.
void Error(lua_State*, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char message[2048];
    Platform::vsnprintf(message, sizeof(message), format, arguments);
    ErrorHandlerHolder::Get()(message);
}

// Linux Civ6 VA 0x3bf1210
bool CallWithErrorHandling(lua_State* L, unsigned int arguments, unsigned int results) {
    ms_CriticalSection.Enter();
    bool succeeded = false;
    const int result = lua_pcall(L, arguments, results, 0);
    if (result == 0) {
        succeeded = true;
    } else {
        switch (result) {
        case -100: Error(L, "Runtime Error: %s", lua_tostring(L, -1)); break;
        case -300: Error(L, "Error Handler Error: %s", lua_tostring(L, -1)); break;
        case -200: Error(L, "Memory Allocation Error: %s", lua_tostring(L, -1)); break;
        default: Error(L, "%s", lua_tostring(L, -1)); break;
        }
        lua_pop(L, 1);
    }
    ms_CriticalSection.Leave();
    return succeeded;
}

// Reports why a protected call failed, with the message it left on the stack.
// Linux Civ6 VA 0x3bf2340
void HandleCPCallError(lua_State* L, int result) {
    switch (result) {
    case -100: Error("Runtime Error: %s", lua_tostring(L, -1)); break;
    case -300: Error("Error Handler Error: %s", lua_tostring(L, -1)); break;
    case -200: Error("Memory Allocation Error: %s", lua_tostring(L, -1)); break;
    default: Error("%s", lua_tostring(L, -1)); break;
    }
}

// Linux Civ6 VA 0x3bf22e0
bool CCallWithErrorHandling(lua_State* L, lua_CFunction function, void* data) {
    bool succeeded = false;
    ms_CriticalSection.Enter();
    const int result = lua_cpcall(L, function, data);
    if (result != 0) {
        HandleCPCallError(L, result);
        lua_pop(L, 1);
    } else {
        succeeded = true;
    }
    ms_CriticalSection.Leave();
    return succeeded;
}

} // namespace Details

} // namespace Lua

#ifdef _MSC_VER
namespace Lua::Details {

// Linux Civ6 VA 0x3bf2540
void Push(lua_State* L, const Table& table) {
    LockAccess();
    lua_State* const owner = table.GetLuaState();
    bool pushed = false;
    if (owner) {
        if (owner != L) {
            if (SharedLuaRegistry::Get()) {
                CheckStack(L, 1);
                const int reference = table.GetRef();
                if (reference != NO_REFERENCE) lua_rawgeti(L, REGISTRY, reference);
                else lua_pushnil(L);
                pushed = true;
            } else {
                Error("Can't push table. It belongs to a different Lua state");
            }
        } else {
            pushed = table.Push();
        }
    }
    if (!pushed) {
        CheckStack(L, 1);
        lua_pushnil(L);
    }
    UnlockAccess();
}

} // namespace Lua::Details
#endif
