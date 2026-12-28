#pragma once
#include "GameCore/Cache/Lua/IGame.hpp"
namespace GameCore::Cache::Lua {
inline const char * IGame::GetInstanceName() { return "Game"; }
}
#include "auto/GameCore/Cache/District/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "lua_State.hpp"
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
