#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IFalloutManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IFalloutManager.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28121e0
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Cache\XP2_Cache_Lua_IFalloutManager.cpp)", "Shared/XP2/Cache/XP2_Cache_Lua_IFalloutManager.cpp"),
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

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Lua/Lua_Types.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28123e0
int32 IGameFalloutManager::lGetReactorByIndex(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    const auto& kMap = Map::GetInstance();
    const int iIndex = int(lua_tointeger(L, 2));
    const auto* pkReactor = pkInstance->GetReactorByIndex(iIndex);
    if (pkReactor) {
        ::Lua::Table t = ::Lua::Table::Create(L, 0, 5);
        t["PlotIndex"] = pkReactor->iPlotIndex;
        t["Owner"] = int(pkReactor->eBuildingOwner);
        const Map::Plot::Instance* const pkPlot = kMap.GetPlot(pkReactor->iPlotIndex);
        if (pkPlot)
            t["CityID"] = int(pkPlot->GetCityAttributes().GetOwningCity().GetID());
        else
            t["CityID"] = -1;
        t["Age"] = pkReactor->iBuildingAge;
        t["LastAccidentTurn"] = pkReactor->iLastAccidentTurn;
        t.Push();
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua::XP2
