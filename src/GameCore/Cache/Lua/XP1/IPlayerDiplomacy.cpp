#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayerDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f2c0
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerDiplomacy.cpp",
            30, 51, 0) IPlayerDiplomacy());
    }
}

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

// Linux XP2 RVA 0x280f520
int32 IPlayerDiplomacy::lGetAllianceLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceLevel);
}

// Linux XP2 RVA 0x280f570
int32 IPlayerDiplomacy::lGetAlliancePointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAlliancePointsPerTurn);
}

// Linux XP2 RVA 0x280f540
int32 IPlayerDiplomacy::lGetAllianceTurnsThisLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceTurnsThisLevel);
}

// Linux XP2 RVA 0x280f550
int32 IPlayerDiplomacy::lGetAllianceTurnsToNextLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceTurnsToNextLevel);
}

// Linux XP2 RVA 0x280f560
int32 IPlayerDiplomacy::lGetAllianceTurnsUntilExpiration(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceTurnsUntilExpiration);
}

// Linux XP2 RVA 0x280f530
int32 IPlayerDiplomacy::lGetAllianceType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAllianceType);
}

} // namespace GameCore::Cache::Lua::XP1
