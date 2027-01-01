namespace GameCore::Unit {

 class Instance;

} // namespace GameCore::Unit

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

using TempUnitArray = ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance *, 8, 1, 51> >;

} // namespace GameCore::Cache::Lua

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnits.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_UnitContainer.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"

namespace GameCore::Cache::Lua {

namespace {

enum class UnitPlotLayer { Base, ByID, ByIndex };

} // namespace

// Linux XP2 RVA 0x27b4b70
void IUnits::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IUnits.cpp)", "Shared/Base/Cache/Cache_Lua_IUnits.cpp"),
            43, 51, 0) IUnits());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x27b4be0
GameCore::Cache::Map::UnitContainer * IUnits::GetInstance(lua_State * arg1, int arg2) {
    return const_cast<GameCore::Cache::Map::UnitContainer *>(&GameCore::Cache::Context::GetMap().GetUnits());
}

// Linux XP2 RVA 0x27b4c00
void IUnits::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lAreUnitsInPlot, "AreUnitsInPlot");
    RegisterMethod(L, lAreUnitsInPlotLayerID, "AreUnitsInPlotLayerID");
    RegisterMethod(L, lGetUnitCountInPlot, "GetUnitCountInPlot");
    RegisterMethod(L, lGetUnitByIndexInPlot, "GetUnitByIndexInPlot");
    RegisterMethod(L, lGetUnitsInPlot, "GetUnitsInPlot");
    RegisterMethod(L, lGetPlayerUnitsInPlot, "GetPlayerUnitsInPlot");
    RegisterMethod(L, lGetPlayerUnitsInPlotLayerID, "GetPlayerUnitsInPlotLayerID");
    RegisterMethod(L, lGetUnitsInPlotLayerID, "GetUnitsInPlotLayerID");
    RegisterMethod(L, lGetUnitsInPlotLayerIndex, "GetUnitsInPlotLayerIndex");
    RegisterMethod(L, lGetUnitCountInPlotLayerID, "GetUnitCountInPlotLayerID");
    RegisterMethod(L, lGetUnitCountInPlotLayerIndex, "GetUnitCountInPlotLayerIndex");
    RegisterMethod(L, lGetLayerCount, "GetLayerCount");
}

// Linux XP2 RVA 0x27b4d10
int32 IUnits::lAreUnitsInPlot(lua_State * L) {
    GameCore::PlotCoord kLocation;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &kLocation, 1, 0, nullptr)) {
        lua_pushboolean(L, GameCore::Cache::Context::GetMap().GetUnits().GetUnitCount(kLocation) > 0);
    } else {
        lua_pushboolean(L, false);
    }
    return 1;
}

// Linux XP2 RVA 0x27b4d80
int32 IUnits::lAreUnitsInPlotLayerID(lua_State * L) {
    GameCore::PlotCoord location;
    int next;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &location, 1, 1, &next)) {
        const int layer = luaL_checkinteger(L, next);
        if (layer != -1) {
            lua_pushboolean(L, GameCore::Cache::Context::GetMap().GetUnits().GetUnitCount(location, layer) > 0);
        } else {
            const auto& units = GameCore::Cache::Context::GetMap().GetUnits();
            units.GetUnits(location, 0u);
            lua_pushboolean(L, units.GetUnitCount(location) > 0);
        }
        return 1;
    }
    lua_pushboolean(L, false);
    return 1;
}

// Linux XP2 RVA 0x27b4e70
int32 IUnits::lGetUnitCountInPlot(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr))
        lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetUnits().GetUnitCount(plotCoord));
    else
        lua_pushinteger(L, 0);
    return 1;
}

// Linux XP2 RVA 0x27b5920
int32 IUnits::lGetUnitCountInPlotLayerID(lua_State * L) {
    GameCore::PlotCoord location;
    int next;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &location, 1, 1, &next)) {
        const int layer = luaL_checkinteger(L, next);
        if (layer != -1) lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetUnits().GetUnitCount(location, layer));
        else lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetUnits().GetUnitCount(location));
        return 1;
    }
    lua_pushinteger(L, 0);
    return 1;
}

// Linux XP2 RVA 0x27b5a00
int32 IUnits::lGetUnitCountInPlotLayerIndex(lua_State * L) {
    GameCore::PlotCoord location;
    int next;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &location, 1, 1, &next)) {
        const int layer = luaL_checkinteger(L, next);
        if (layer != -1) {
            if (layer >= 0 && layer < GameCore::Cache::Context::GetMap().GetUnits().GetLayerCount())
                lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetUnits().GetUnitCountByIndex(location, layer));
            else
                lua_pushinteger(L, 0);
        } else {
            lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetUnits().GetUnitCount(location));
        }
        return 1;
    }
    lua_pushinteger(L, 0);
    return 1;
}

// Linux XP2 RVA 0x27b5b10
int32 IUnits::lGetLayerCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetLayerCount());
    return 1;
}

namespace {

int32 PushUnitsAtPlot(lua_State* L, UnitPlotLayer mode, bool filterPlayer) {
    ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::DefaultInline<Unit::Instance*, 8, 1, 51>> result;
    const auto player = filterPlayer ? static_cast<PlayerTypes>(luaL_checkinteger(L, 1)) : PlayerTypes(-1);
    PlotCoord location;
    int next;
    const bool layered = mode != UnitPlotLayer::Base;
    if (Utility::GetPlotLocation(L, &location, filterPlayer ? 2 : 1, layered ? 1 : 0, layered ? &next : nullptr)) {
        const int layer = layered ? luaL_checkinteger(L, next) : 0;
        const auto& units = Context::GetMap().GetUnits();
        auto append = [&](const GameCore::Map::ComponentIDFixedVector& ids) {
            for (const auto& id : ids) {
                if (!id.IsValid()) continue;
                auto* unit = Context::GetPlayer(id.GetOwner()).GetUnits().Find(id.GetID());
                if (unit && (!filterPlayer || unit->GetOwner() == player)) result.push_back(unit);
            }
        };
        if (layer == -1) {
            for (int i = 0; i < units.GetLayerCount(); ++i)
                append(units.GetUnitsByIndex(location.x, location.y, i));
        } else if (mode == UnitPlotLayer::ByIndex) {
            if (layer >= 0 && layer < units.GetLayerCount())
                append(units.GetUnitsByIndex(location.x, location.y, layer));
        } else {
            append(units.GetUnits(location, static_cast<uint>(layer)));
        }
    }
    lua_createtable(L, result.size(), 0);
    int i = 1;
    for (auto* unit : result) {
        IUnit::Push(L, unit);
        lua_rawseti(L, -2, i++);
    }
    return 1;
}

} // namespace

int32 IUnits::lGetUnitsInPlot(lua_State* L) {
    return PushUnitsAtPlot(L, UnitPlotLayer::Base, false);
}

int32 IUnits::lGetPlayerUnitsInPlot(lua_State* L) {
    return PushUnitsAtPlot(L, UnitPlotLayer::Base, true);
}

int32 IUnits::lGetUnitsInPlotLayerID(lua_State* L) {
    GetInstance(L, 1);
    return PushUnitsAtPlot(L, UnitPlotLayer::ByID, false);
}

int32 IUnits::lGetPlayerUnitsInPlotLayerID(lua_State* L) {
    return PushUnitsAtPlot(L, UnitPlotLayer::ByID, true);
}

int32 IUnits::lGetUnitsInPlotLayerIndex(lua_State* L) {
    GetInstance(L, 1);
    return PushUnitsAtPlot(L, UnitPlotLayer::ByIndex, false);
}

int32 IUnits::lGetUnitByIndexInPlot(lua_State* L) {
    Unit::Instance* unit = nullptr;
    PlotCoord location;
    int next;
    if (Utility::GetPlotLocation(L, &location, 1, 1, &next)) {
        const int index = luaL_checkinteger(L, next);
        const auto& ids = Context::GetMap().GetUnits().GetUnits(location, 0u);
        if (static_cast<uint>(index) < ids.size()) {
            const auto& id = ids.at(index);
            if (id.IsValid()) {
                auto& kPlayer = Context::GetPlayer(id.GetOwner());
                unit = kPlayer.GetUnits().Find(id.GetID());
            }
        }
    }
    IUnit::Push(L, unit);
    return 1;
}

} // namespace GameCore::Cache::Lua
