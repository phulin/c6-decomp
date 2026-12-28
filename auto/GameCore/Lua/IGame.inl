#pragma once
#include "GameCore/Lua/IGame.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Lua/IGameHeroesManager.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline int32 IGame::lGetHeroesManager(lua_State* L) {
    if (!GetInstance(L, 1)) return 0;
    IGameHeroesManager::Push(L, &Game::HeroesManager::Edit());
    return 1;
}
}
namespace GameCore::Lua {
inline const char * IGame::GetInstanceName() { return "Game"; }
}
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentGameTurn(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentGameTurn);
}
}
namespace GameCore::Lua {
inline int32 IGame::lSetCurrentGameTurn(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::SetCurrentGameTurn);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetLocalPlayer(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetLocalPlayer);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetLocalObserver(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetLocalObserver);
}
}
namespace GameCore::Lua {
inline int32 IGame::lObserverCanSeePlayer(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::ObserverCanSeePlayer);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetRandomSeed(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetRandomSeed);
}
}
namespace GameCore::Lua {
inline int32 IGame::lSetRandomSeed(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::SetRandomSeed);
}
}
namespace GameCore::Lua {
inline int32 IGame::lIsAllowStrategicCommands(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::IsAllowStrategicCommands);
}
}
namespace GameCore::Lua {
inline int32 IGame::lIsAllowTacticalCommands(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::IsAllowTacticalCommands);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentTurnPhase(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentTurnPhase);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentTurnPhaseName(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentTurnPhaseName);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentTurnSegment(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentTurnSegment);
}
}
namespace GameCore::Lua {
inline int32 IGame::lGetCurrentTurnSegmentName(lua_State* L) {
    return BasicLuaMethod(L, &Game::Instance::GetCurrentTurnSegmentName);
}
}
