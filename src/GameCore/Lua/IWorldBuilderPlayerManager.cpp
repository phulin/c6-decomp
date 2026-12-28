#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Lua/IWorldBuilderPlayerManager.hpp"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/StartPosInfo.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IWorldBuilderPlayerManager.cpp.h"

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

// Linux XP2 RVA 0x2d478a0
int32 IWorldBuilderPlayerManager::lGetStartPositionInfo(lua_State * L) {
    const auto & map = GameCore::Map::GetInstance();
    GameCore::PlotCoord plot;
    int nextParameterIndex;
    if (lua_gettop(L) >= 2 &&
        IMapPlot::GetPlotLocation(L, &plot, 2, 0, &nextParameterIndex) &&
        map.IsPlot(plot)) {
        const auto info = map.GetStartPositioner().GetStartPosInfo(map.GetPlotIndex(plot));
        if (info.m_eType != GameCore::Map::StartPosType::NONE) {
            lua_createtable(L, 0, 2);
            switch (info.m_eType) {
            case GameCore::Map::StartPosType::PLAYER:
                lua_pushstring(L, "Player");
                lua_setfield(L, -2, "Type");
                lua_pushinteger(L, static_cast<int>(info.m_ePlayer));
                lua_setfield(L, -2, "Player");
                break;
            case GameCore::Map::StartPosType::LEADER:
                lua_pushstring(L, "Leader");
                lua_setfield(L, -2, "Type");
                lua_pushinteger(L, static_cast<int>(info.m_eLeader));
                lua_setfield(L, -2, "Leader");
                break;
            case GameCore::Map::StartPosType::CIV:
                lua_pushstring(L, "Civilization");
                lua_setfield(L, -2, "Type");
                lua_pushinteger(L, static_cast<int>(info.m_eCiv));
                lua_setfield(L, -2, "Civilization");
                break;
            case GameCore::Map::StartPosType::RANDOM_MAJOR:
                lua_pushstring(L, "RandomMajor");
                lua_setfield(L, -2, "Type");
                break;
            case GameCore::Map::StartPosType::RANDOM_MINOR:
                lua_pushstring(L, "RandomMinor");
                lua_setfield(L, -2, "Type");
                break;
            default:
                return 1;
            }
            return 1;
        }
    }
    lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x2d479f0
int32 IWorldBuilderPlayerManager::lGetStartPositionPlayer(lua_State * L) {
    const auto & map = GameCore::Map::GetInstance();
    GameCore::PlotCoord plot;
    int nextParameterIndex;
    int player = -1;
    if (lua_gettop(L) >= 2 &&
        IMapPlot::GetPlotLocation(L, &plot, 2, 0, &nextParameterIndex) &&
        map.IsPlot(plot)) {
        const auto info = map.GetStartPositioner().GetStartPosInfo(map.GetPlotIndex(plot));
        player = info.m_eType == GameCore::Map::StartPosType::PLAYER
            ? static_cast<int>(info.m_ePlayer)
            : -1;
    }
    lua_pushinteger(L, player);
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d46f20
int32 IWorldBuilderPlayerManager::lClearPlayerStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::WorldBuilder::Player::Manager::GetInstance().ClearPlayerStartingPosition(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d46f70
int32 IWorldBuilderPlayerManager::lClearStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
            GameCore::WorldBuilder::Player::Manager::GetInstance().ClearStartingPosition(plotCoord);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d47740
int32 IWorldBuilderPlayerManager::lGetMaxPlayers(lua_State * L) {
    lua_pushinteger(L, 64);
    return 1;
}

// Linux XP2 RVA 0x2d46e40
int32 IWorldBuilderPlayerManager::lSetRandomMajorStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
            GameCore::WorldBuilder::Player::Manager::GetInstance().SetRandomMajorStartingPosition(plotCoord);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d46eb0
int32 IWorldBuilderPlayerManager::lSetRandomMinorStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
            GameCore::WorldBuilder::Player::Manager::GetInstance().SetRandomMinorStartingPosition(plotCoord);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d46ad0
int32 IWorldBuilderPlayerManager::lUninitializePlayer(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::WorldBuilder::Player::Manager::GetInstance().UninitializePlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
