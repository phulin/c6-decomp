#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayerDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP1/IPlayerDiplomacy.cpp.h"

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

namespace GameCore::Cache::Lua::XP1 {













} // namespace GameCore::Cache::Lua::XP1
