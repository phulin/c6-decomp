#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.h"
namespace GameCore::Cache::Lua {
inline const char * IGame::GetInstanceName() { return "Game"; }
}
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentGameTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentGameTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnPhase(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnPhase);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnPhaseName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnPhaseName);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnSegmentName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnSegmentName);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnPhaseSound(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnPhaseSound);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetCurrentTurnSegment(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetCurrentTurnSegment);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetGameEndTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetGameEndTurn);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetGreatWorkTypeFromIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetGreatWorkTypeFromIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetLocalObserver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetLocalObserver);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetLocalPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetLocalPlayer);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lGetMaxGameTurns(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::GetMaxGameTurns);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lIsAllowStrategicCommands(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::IsAllowStrategicCommands);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lIsAllowTacticalCommands(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::IsAllowTacticalCommands);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGame::lObserverCanSeePlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Instance::ObserverCanSeePlayer);
}
}
