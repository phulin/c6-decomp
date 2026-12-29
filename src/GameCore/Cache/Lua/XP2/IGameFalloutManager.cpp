#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Game/Fallout/Manager.hpp"
#include "GameCore/Cache/Lua/XP2/IGameFalloutManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP2/IGameFalloutManager.cpp.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28121e0
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_IFalloutManager.cpp"),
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

#ifdef _MSC_VER
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Game/Fallout/NuclearReactors.hpp"
#include "auto/GameCore/Map/Plot/CityAttributes.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "Lua/Table.inl"

namespace GameCore::Cache::Lua::XP2 {

int32 IGameFalloutManager::lGetReactorByIndex(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto& map = Map::GetInstance();
    const auto* reactor = manager->GetReactorByIndex(lua_tointeger(L, 2));
    if (!reactor) return 0;
    auto table = ::Lua::Table::Create(L, 0, 5);
    table["PlotIndex"] = reactor->iPlotIndex;
    table["Owner"] = static_cast<int>(reactor->eBuildingOwner);
    const auto* plot = map.GetPlot(reactor->iPlotIndex);
    table["CityID"] = plot ? static_cast<int>(plot->GetCityAttributes().GetOwningCity().GetID()) : -1;
    table["Age"] = reactor->iBuildingAge;
    table["LastAccidentTurn"] = reactor->iLastAccidentTurn;
    table.Push();
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
#endif
