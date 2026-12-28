#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Game/Fallout/Manager.hpp"
#include "GameCore/Cache/Lua/XP2/IGameFalloutManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28121e0
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IFalloutManager.cpp",
            22, 51, 0) IGameFalloutManager());
    }
}

// Linux XP2 RVA 0x2812250
void IGameFalloutManager::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IGameFalloutManager::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetReactorAge, 0, "lGetReactorAge", 0);
    lua_setfield(L, t, "GetReactorAge");
    hks_pushnamedcclosure(L, lGetReactorAccidentThreshold, 0, "lGetReactorAccidentThreshold", 0);
    lua_setfield(L, t, "GetReactorAccidentThreshold");
    hks_pushnamedcclosure(L, lGetReactorCount, 0, "lGetReactorCount", 0);
    lua_setfield(L, t, "GetReactorCount");
    hks_pushnamedcclosure(L, lGetReactorByIndex, 0, "lGetReactorByIndex", 0);
    lua_setfield(L, t, "GetReactorByIndex");
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812650
int32 IGameFalloutManager::lGetReactorCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Fallout::Manager::GetReactorCount);
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812380
int32 IGameFalloutManager::lGetReactorAccidentThreshold(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 2, true);
    if (instance2) {
        lua_pushinteger(L, instance->GetReactorAccidentThreshold(instance2));
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x2812320
int32 IGameFalloutManager::lGetReactorAge(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 2, true);
    if (instance2) {
        lua_pushinteger(L, instance->GetReactorAge(instance2));
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
