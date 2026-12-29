#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IFalloutManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IFalloutManager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IFalloutManager.inl"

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
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"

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
