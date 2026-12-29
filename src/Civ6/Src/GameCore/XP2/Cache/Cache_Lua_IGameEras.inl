#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameEras.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
namespace GameCore::Cache::Lua {
inline void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IGameEras::GetTypeName() { return "CacheGameEras"; }
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetCurrentEra(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEra);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetCurrentEraMaximumEndTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraMaximumEndTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetCurrentEraMinimumEndTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraMinimumEndTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetCurrentEraNumPlayersAsOrLessAdvanced(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraNumPlayersAsOrLessAdvanced);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetCurrentEraNumPlayersMoreAdvanced(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraNumPlayersMoreAdvanced);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetCurrentEraStartTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraStartTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetFinalEra(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetFinalEra);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetNextEraCountdown(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetNextEraCountdown);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetPlayerCurrentScore(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerCurrentScore);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetPlayerDarkAgeThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerDarkAgeThreshold);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetPlayerGoldenAgeThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerGoldenAgeThreshold);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetPlayerNumAllowedCommemorations(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerNumAllowedCommemorations);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetPlayerPreviousDarkAgeThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerPreviousDarkAgeThreshold);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetPlayerPreviousGoldenAgeThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerPreviousGoldenAgeThreshold);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetPlayerPreviousScore(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerPreviousScore);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lGetPlayerThresholdBaseline(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerThresholdBaseline);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lHasDarkAge(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::HasDarkAge);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lHasGoldenAge(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::HasGoldenAge);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lHasHeroicGoldenAge(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::HasHeroicGoldenAge);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameEras::lIsPlayerAlwaysAllowedCommemorationQuest(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::IsPlayerAlwaysAllowedCommemorationQuest);
}
}
