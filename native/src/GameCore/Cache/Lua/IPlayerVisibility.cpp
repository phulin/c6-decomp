#include "GameCore/Cache/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/PlayerReference.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa470
void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27aa910
const char * IPlayerVisibility::GetTypeName() { return "CachePlayerVisibility"; }

// Linux XP2 RVA 0x27aa0e0
void IPlayerVisibility::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsRevealed, 0, "lIsRevealed", 0);
    lua_setfield(L, t, "IsRevealed");
    hks_pushnamedcclosure(L, lIsVisible, 0, "lIsVisible", 0);
    lua_setfield(L, t, "IsVisible");
    hks_pushnamedcclosure(L, lIsUnitVisible, 0, "lIsUnitVisible", 0);
    lua_setfield(L, t, "IsUnitVisible");
    hks_pushnamedcclosure(L, lGetState, 0, "lGetState", 0);
    lua_setfield(L, t, "GetState");
    hks_pushnamedcclosure(L, lGetLayerValue, 0, "lGetLayerValue", 0);
    lua_setfield(L, t, "GetLayerValue");
}

} // namespace GameCore::Cache::Lua
