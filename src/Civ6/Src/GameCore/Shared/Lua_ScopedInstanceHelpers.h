#pragma once

struct lua_State;

namespace GameCore::Lua {
void PushScopedInstanceTypeName(lua_State*, int);
bool CheckScopedInstanceType(lua_State*, int, const char*);
} // namespace GameCore::Lua
