#pragma once

// Declarations shared by the host's half of the Lua wrapper library. XP2 has the
// templates and small accessors in src/Lua and imports the rest from the host.

#include "GameCore/Lua/API.hpp"
#include "Lua/String.hpp"
#include "Lua/Table.hpp"
#include "Lua/Value.hpp"
#include "lua_State.hpp"

int luaL_ref(lua_State* L, int table);
void luaL_unref(lua_State* L, int table, int reference);
void lua_pushvalue(lua_State* L, int index);
int lua_equal(lua_State* L, int left, int right);
int lua_next(lua_State* L, int index);
int lua_pcall(lua_State* L, int arguments, int results, int handler);
int lua_cpcall(lua_State* L, lua_CFunction function, void* data);

namespace Lua {

constexpr int REGISTRY = -10000;
constexpr int NO_REFERENCE = -2;

namespace Details {

void LockAccess();
void UnlockAccess();
void Error(const char* format, ...);
void Error(lua_State* L, const char* format, ...);
bool CallWithErrorHandling(lua_State* L, unsigned int arguments, unsigned int results);

} // namespace Details

// Makes room for values the caller is about to push.
inline __attribute__((always_inline)) void CheckStack(lua_State* L, int count) {
    if (L->m_apistack.top + count > L->m_apistack.alloc_top) L->m_callStack.growApiStack(L, count);
}

} // namespace Lua
