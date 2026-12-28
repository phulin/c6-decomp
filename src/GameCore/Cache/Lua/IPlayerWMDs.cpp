#include "GameCore/WMDTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayerWMDs.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/WMDs.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerWMDs.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9d0
const char * IPlayerWMDs::GetTypeName() { return "CachePlayerWMDs"; }

// Linux XP2 RVA 0x27aabf0
void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27aab80
void IPlayerWMDs::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerWMDs.cpp",
            27, 51, 0) IPlayerWMDs());
    }
}

// Linux XP2 RVA 0x27aac00
void IPlayerWMDs::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetWeaponCount, 0, "lGetWeaponCount", 0);
    lua_setfield(L, t, "GetWeaponCount");
    hks_pushnamedcclosure(L, lCanDeployWMD, 0, "lCanDeployWMD", 0);
    lua_setfield(L, t, "CanDeployWMD");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aacc0
int32 IPlayerWMDs::lCanDeployWMD(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    lua_pushinteger(L, instance->GetWeaponCount(static_cast<GameCore::WMDTypes>(value)));
    lua_pushboolean(L, instance->CanDeployWMD(static_cast<GameCore::WMDTypes>(value)));
    return 1;
}

// Linux XP2 RVA 0x27aac70
int32 IPlayerWMDs::lGetWeaponCount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetWeaponCount(static_cast<GameCore::WMDTypes>(lua_tointeger(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua
