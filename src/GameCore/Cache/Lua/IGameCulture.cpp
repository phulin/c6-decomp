#include "GameCore/Cache/Lua/IGameCulture.hpp"
#include "Lua/Table.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IGameCulture.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b360
const char * IGameCulture::GetTypeName() { return "CacheGameCulture"; }

// Linux XP2 RVA 0x278b500
void IGameCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x278b370
void IGameCulture::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetActiveCivicNodes, 0, "lGetActiveCivicNodes", 0);
    lua_setfield(L, t, "GetActiveCivicNodes");
}

} // namespace GameCore::Cache::Lua
