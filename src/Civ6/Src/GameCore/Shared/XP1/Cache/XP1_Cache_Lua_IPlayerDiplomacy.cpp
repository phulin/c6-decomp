#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerDiplomacy.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDiplomacy.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f330
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetAllianceLevel, 0, "lGetAllianceLevel", 0);
    lua_setfield(L, t, "GetAllianceLevel");
    hks_pushnamedcclosure(L, lGetAllianceType, 0, "lGetAllianceType", 0);
    lua_setfield(L, t, "GetAllianceType");
    hks_pushnamedcclosure(L, lGetAllianceTurnsThisLevel, 0, "lGetAllianceTurnsThisLevel", 0);
    lua_setfield(L, t, "GetAllianceTurnsThisLevel");
    hks_pushnamedcclosure(L, lGetAllianceTurnsToNextLevel, 0, "lGetAllianceTurnsToNextLevel", 0);
    lua_setfield(L, t, "GetAllianceTurnsToNextLevel");
    hks_pushnamedcclosure(L, lGetAllianceTurnsUntilExpiration, 0, "lGetAllianceTurnsUntilExpiration", 0);
    lua_setfield(L, t, "GetAllianceTurnsUntilExpiration");
    hks_pushnamedcclosure(L, lGetAlliancePointsPerTurn, 0, "lGetAlliancePointsPerTurn", 0);
    lua_setfield(L, t, "GetAlliancePointsPerTurn");
    hks_pushnamedcclosure(L, lGetAlliancePointsTooltip, 0, "lGetAlliancePointsTooltip", 0);
    lua_setfield(L, t, "GetAlliancePointsTooltip");
}

} // namespace GameCore::Cache::Lua::XP1

#ifdef _MSC_VER

namespace GameCore::Cache::Lua::XP1 {

int32 IPlayerDiplomacy::lGetAlliancePointsTooltip(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushstring(L, instance->GetAlliancePointsTooltip(static_cast<PlayerTypes>(lua_tointeger(L, 2))).c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP1
#endif

namespace GameCore::Cache::Lua::XP1 {

void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerDiplomacy.cpp",
            30, 51, 0) IPlayerDiplomacy());
    }
}

} // namespace GameCore::Cache::Lua::XP1
