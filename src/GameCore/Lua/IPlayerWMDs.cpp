#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/WMDTypes.hpp"
#include "GameCore/Functions.hpp"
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

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf450
int32 IPlayerWMDs::lCanDeployWMD(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    lua_pushinteger(L, instance->GetWeaponCount(static_cast<GameCore::WMDTypes>(numberOrHash)));
    lua_pushboolean(L, instance->CanDeployWMD(static_cast<GameCore::WMDTypes>(numberOrHash)));
    return 1;
}

// Linux XP2 RVA 0x2cdf400
int32 IPlayerWMDs::lGetWeaponCount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetWeaponCount(static_cast<GameCore::WMDTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2))));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf4b0
int32 IPlayerWMDs::lChangeWeaponCount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->ChangeWeaponCount(static_cast<GameCore::WMDTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)), lua_tointeger(L, 3));
    return 0;
}

} // namespace GameCore::Lua
