#include "GameCore/Lua/XP2/IGameFalloutManager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/CityID.hpp"
#include "Lua/Table.inl"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/XP2/IGameFalloutManager.cpp.h"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceae40
int32 IGameFalloutManager::lGetReactorByIndex(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    const int iIndex = int(lua_tointeger(L, 2));
    const auto* pkReactor = pkInstance->GetReactorByIndex(iIndex);
    if (pkReactor) {

        ::Lua::Table t = ::Lua::Table::Create(L, 0, 5);
        t["PlotIndex"] = pkReactor->iPlotIndex;
        t["Owner"] = int(pkReactor->eBuildingOwner);

        const GameCore::Map::Plot::Instance* const pkPlot = kMap.GetPlot(pkReactor->iPlotIndex);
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

// Linux XP2 RVA 0x2ceb0b0
int32 IGameFalloutManager::lGetReactorCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::Fallout::Manager::GetReactorCount);
}

// Linux XP2 RVA 0x2cead60
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IFalloutManager.cpp",
            19, 51, 0) IGameFalloutManager());
    }
}

// Linux XP2 RVA 0x2ceadd0
void IGameFalloutManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IGameFalloutManager::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetReactorCount, 0, "lGetReactorCount", 0);
    lua_setfield(L, t, "GetReactorCount");
    hks_pushnamedcclosure(L, lGetReactorByIndex, 0, "lGetReactorByIndex", 0);
    lua_setfield(L, t, "GetReactorByIndex");
}

} // namespace GameCore::Lua::XP2
