#include "GameCore/Cache/Lua/IPlayerImprovements.hpp"
#include "GameCore/Cache/Player/Improvements.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9e0
const char * IPlayerImprovements::GetTypeName() { return "CachePlayerImprovements"; }

// Linux XP2 RVA 0x27a4ee0
void IPlayerImprovements::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a4e70
void IPlayerImprovements::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerImprovements>();
}

// Linux XP2 RVA 0x27a4ef0
void IPlayerImprovements::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetImprovementPlots, 0, "lGetImprovementPlots", 0);
    lua_setfield(L, t, "GetImprovementPlots");
}

} // namespace GameCore::Cache::Lua
