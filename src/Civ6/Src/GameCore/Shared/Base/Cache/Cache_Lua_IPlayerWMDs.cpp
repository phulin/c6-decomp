#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerWMDs.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aab80
void IPlayerWMDs::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IPlayerWMDs.cpp)", "Shared/Base/Cache/Cache_Lua_IPlayerWMDs.cpp"),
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

// Linux XP2 RVA 0x27aabf0
void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
