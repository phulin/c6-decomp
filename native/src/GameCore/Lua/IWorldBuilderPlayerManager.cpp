#include "GameCore/Lua/IWorldBuilderPlayerManager.hpp"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42200
const char * IWorldBuilderPlayerManager::GetTypeName() { return "WorldBuilderPlayerManager"; }

// Linux XP2 RVA 0x2d47aa0
void IWorldBuilderPlayerManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2d46610
void IWorldBuilderPlayerManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lInitializePlayer, 0, "lInitializePlayer", 0);
    lua_setfield(L, t, "InitializePlayer");
    hks_pushnamedcclosure(L, lUninitializePlayer, 0, "lUninitializePlayer", 0);
    lua_setfield(L, t, "UninitializePlayer");
    hks_pushnamedcclosure(L, lIsPlayerInitialized, 0, "lIsPlayerInitialized", 0);
    lua_setfield(L, t, "IsPlayerInitialized");
    hks_pushnamedcclosure(L, lSetPlayerLeader, 0, "lSetPlayerLeader", 0);
    lua_setfield(L, t, "SetPlayerLeader");
    hks_pushnamedcclosure(L, lSetPlayerSlotStatus, 0, "lSetPlayerSlotStatus", 0);
    lua_setfield(L, t, "SetPlayerSlotStatus");
    hks_pushnamedcclosure(L, lSetPlayerStartingPosition, 0, "lSetPlayerStartingPosition", 0);
    lua_setfield(L, t, "SetPlayerStartingPosition");
    hks_pushnamedcclosure(L, lSetLeaderStartingPosition, 0, "lSetLeaderStartingPosition", 0);
    lua_setfield(L, t, "SetLeaderStartingPosition");
    hks_pushnamedcclosure(L, lSetCivilizationStartingPosition, 0, "lSetCivilizationStartingPosition", 0);
    lua_setfield(L, t, "SetCivilizationStartingPosition");
    hks_pushnamedcclosure(L, lSetRandomMajorStartingPosition, 0, "lSetRandomMajorStartingPosition", 0);
    lua_setfield(L, t, "SetRandomMajorStartingPosition");
    hks_pushnamedcclosure(L, lSetRandomMinorStartingPosition, 0, "lSetRandomMinorStartingPosition", 0);
    lua_setfield(L, t, "SetRandomMinorStartingPosition");
    hks_pushnamedcclosure(L, lClearPlayerStartingPosition, 0, "lClearPlayerStartingPosition", 0);
    lua_setfield(L, t, "ClearPlayerStartingPosition");
    hks_pushnamedcclosure(L, lClearStartingPosition, 0, "lClearStartingPosition", 0);
    lua_setfield(L, t, "ClearStartingPosition");
    hks_pushnamedcclosure(L, lSetPlayerEra, 0, "lSetPlayerEra", 0);
    lua_setfield(L, t, "SetPlayerEra");
    hks_pushnamedcclosure(L, lSetPlayerHasTech, 0, "lSetPlayerHasTech", 0);
    lua_setfield(L, t, "SetPlayerHasTech");
    hks_pushnamedcclosure(L, lSetPlayerHasCivic, 0, "lSetPlayerHasCivic", 0);
    lua_setfield(L, t, "SetPlayerHasCivic");
    hks_pushnamedcclosure(L, lSetPlayerGold, 0, "lSetPlayerGold", 0);
    lua_setfield(L, t, "SetPlayerGold");
    hks_pushnamedcclosure(L, lSetPlayerFaith, 0, "lSetPlayerFaith", 0);
    lua_setfield(L, t, "SetPlayerFaith");
    hks_pushnamedcclosure(L, lAddPlayer, 0, "lAddPlayer", 0);
    lua_setfield(L, t, "AddPlayer");
    hks_pushnamedcclosure(L, lGetSlotStatus, 0, "lGetSlotStatus", 0);
    lua_setfield(L, t, "GetSlotStatus");
    hks_pushnamedcclosure(L, lGetPlayerConfig, 0, "lGetPlayerConfig", 0);
    lua_setfield(L, t, "GetPlayerConfig");
    hks_pushnamedcclosure(L, lGetMaxPlayers, 0, "lGetMaxPlayers", 0);
    lua_setfield(L, t, "GetMaxPlayers");
    hks_pushnamedcclosure(L, lPlayerHasTech, 0, "lPlayerHasTech", 0);
    lua_setfield(L, t, "PlayerHasTech");
    hks_pushnamedcclosure(L, lPlayerHasCivic, 0, "lPlayerHasCivic", 0);
    lua_setfield(L, t, "PlayerHasCivic");
    hks_pushnamedcclosure(L, lGetStartPositionInfo, 0, "lGetStartPositionInfo", 0);
    lua_setfield(L, t, "GetStartPositionInfo");
    hks_pushnamedcclosure(L, lGetStartPositionPlayer, 0, "lGetStartPositionPlayer", 0);
    lua_setfield(L, t, "GetStartPositionPlayer");
}

} // namespace GameCore::Lua
