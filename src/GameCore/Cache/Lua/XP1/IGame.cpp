#include "auto/GameCore/Cache/Game/Instance.inl"
#include "GameCore/Cache/Lua/IEmergencyManager.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/IGameEras.hpp"
#include "GameCore/Cache/Lua/IGameHistoryManager.hpp"
#include "GameCore/Cache/Lua/XP1/IGame.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP1/IGame.cpp.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280df60
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetHistoryManager, "GetHistoryManager");
    RegisterMethod(L, lGetEras, "GetEras");
    RegisterMethod(L, lGetEmergencyManager, "GetEmergencyManager");
}



} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280e030
int32 IGame::lGetEmergencyManager(lua_State * L) {
    auto* instance = GetInstance(L, 0);
    if (instance) {
        GameCore::Cache::Lua::IEmergencyManager::Push(L, const_cast<GameCore::Cache::Emergency::Manager *>(&instance->GetEmergencyManager()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x280dff0
int32 IGame::lGetEras(lua_State * L) {
    auto* instance = GetInstance(L, 0);
    if (instance) {
        GameCore::Cache::Lua::IGameEras::Push(L, const_cast<GameCore::Cache::Game::Eras *>(&instance->GetEras()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x280dfb0
int32 IGame::lGetHistoryManager(lua_State * L) {
    auto* instance = GetInstance(L, 0);
    if (instance) {
        GameCore::Cache::Lua::IGameHistoryManager::Push(L, const_cast<GameCore::Cache::Game::History::Manager *>(&instance->GetHistoryManager()));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua::XP1
