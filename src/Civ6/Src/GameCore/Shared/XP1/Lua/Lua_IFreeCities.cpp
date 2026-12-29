#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IFreeCities.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "au/GameCore/Lua/IFreeCities.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb2330
void IFreeCities::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetIndex, 0, "lGetIndex", 0);
    lua_setfield(L, t, "GetIndex");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetPlot, 0, "lGetPlot", 0);
    lua_setfield(L, t, "GetPlot");
    hks_pushnamedcclosure(L, lGetUrbanDefenses, 0, "lGetUrbanDefenses", 0);
    lua_setfield(L, t, "GetUrbanDefenses");
}

// Linux XP2 RVA 0x2cb2450
int32 IFreeCities::lGetLocation(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLocation());
    return 1;
}

// Linux XP2 RVA 0x2cb2480
int32 IFreeCities::lGetPlot(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const auto* plot = Context::Globals::GetMap()->GetPlot(city->GetLocation());
    if (plot) {
        IMapPlot::Push(L, const_cast<Map::Plot::Instance*>(plot));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua
