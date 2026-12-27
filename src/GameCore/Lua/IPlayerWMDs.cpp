#include "GameCore/Lua/IPlayerWMDs.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IPlayerWMDs.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6290
const char * IPlayerWMDs::GetTypeName() { return "PlayerWMDs"; }

// Linux XP2 RVA 0x2cdf500
void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdf370
void IPlayerWMDs::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetWeaponCount, 0, "lGetWeaponCount", 0);
    lua_setfield(L, t, "GetWeaponCount");
    hks_pushnamedcclosure(L, lCanDeployWMD, 0, "lCanDeployWMD", 0);
    lua_setfield(L, t, "CanDeployWMD");
    hks_pushnamedcclosure(L, lChangeWeaponCount, 0, "lChangeWeaponCount", 0);
    lua_setfield(L, t, "ChangeWeaponCount");
}

} // namespace GameCore::Lua
