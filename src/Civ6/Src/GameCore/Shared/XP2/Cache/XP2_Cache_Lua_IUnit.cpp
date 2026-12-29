#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IUnitRockBand.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IUnit.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2814590
void IUnit::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Cache\XP2_Cache_Lua_IUnit.cpp)", "Shared/XP2/Cache/XP2_Cache_Lua_IUnit.cpp"),
            22, 51, 0) IUnit());
    }
}

// Linux XP2 RVA 0x2814600
void IUnit::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IUnit::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetRockBand, 0, "lGetRockBand", 0);
    lua_setfield(L, t, "GetRockBand");
    hks_pushnamedcclosure(L, lGetUpgradeResourceCost, 0, "lGetUpgradeResourceCost", 0);
    lua_setfield(L, t, "GetUpgradeResourceCost");
}

// Linux XP2 RVA 0x28146a0
int32 IUnit::lGetUpgradeResourceCost(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto upgradeResource = instance->GetUpgradeResource();
    const auto upgradeResourceCost = instance->GetUpgradeResourceCost();
    lua_pushinteger(L, static_cast<int>(upgradeResource));
    lua_pushinteger(L, upgradeResourceCost);
    return 2;
}

// Linux XP2 RVA 0x2814670
int32 IUnit::lGetRockBand(lua_State * L) {
    GameCore::Cache::Lua::IUnitRockBand::Push(L, const_cast<GameCore::Cache::Unit::RockBand *>(&GetInstance(L, 1, true)->GetRockBand()));
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
