#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Lua {

using TempUnitArray = ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance *, 8, 1, 51> >;

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnits.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce6870
void IUnits::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lAreUnitsInPlot, "AreUnitsInPlot");
    RegisterMethod(L, lAreUnitsInPlotLayerID, "AreUnitsInPlotLayerID");
    RegisterMethod(L, lGetUnitCountInPlot, "GetUnitCountInPlot");
    RegisterMethod(L, lGetUnitCountInPlotLayerID, "GetUnitCountInPlotLayerID");
    RegisterMethod(L, lGetUnitByIndexInPlot, "GetUnitByIndexInPlot");
    RegisterMethod(L, lGetUnitsInPlot, "GetUnitsInPlot");
    RegisterMethod(L, lGetUnitsInPlotLayerID, "GetUnitsInPlotLayerID");
}

// Linux XP2 RVA 0x2ce6910
int32 IUnits::lAreUnitsInPlot(lua_State* L) {
    PlotCoord location;
    if (Utility::GetPlotLocation(L, &location, 1, 0, nullptr))
        lua_pushboolean(L, Context::Globals::GetMap()->GetUnits().GetUnitCount(location) > 0);
    else
        lua_pushboolean(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2ce6a60
int32 IUnits::lGetUnitCountInPlot(lua_State* L) {
    PlotCoord location;
    if (Utility::GetPlotLocation(L, &location, 1, 0, nullptr))
        lua_pushinteger(L, Context::Globals::GetMap()->GetUnits().GetUnitCount(location));
    else
        lua_pushinteger(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2ce6850
Map::UnitContainer* IUnits::GetInstance(lua_State*, int) {
    return const_cast<Map::UnitContainer*>(&Context::Globals::GetMap()->GetUnits());
}

// Linux XP2 RVA 0x2ce6980
int32 IUnits::lAreUnitsInPlotLayerID(lua_State* L) {
    PlotCoord location;
    int next;
    if (Utility::GetPlotLocation(L, &location, 1, 1, &next)) {
        const int layer = luaL_checkinteger(L, next);
        const auto& units = Context::Globals::GetMap()->GetUnits();
        if (layer != -1) {
            lua_pushboolean(L, units.GetUnitCount(location, layer) > 0);
        } else {
            int count = 0;
            for (int i = 0; i < units.GetLayerCount(); ++i)
                count += units.GetUnitCountByIndex(location, i);
            lua_pushboolean(L, count > 0);
        }
    } else {
        lua_pushboolean(L, 0);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce6ad0
int32 IUnits::lGetUnitCountInPlotLayerID(lua_State* L) {
    PlotCoord location;
    int next;
    if (Utility::GetPlotLocation(L, &location, 1, 1, &next)) {
        const int layer = luaL_checkinteger(L, next);
        const auto& units = Context::Globals::GetMap()->GetUnits();
        if (layer != -1) {
            lua_pushinteger(L, units.GetUnitCount(location, layer));
        } else {
            int count = 0;
            for (int i = 0; i < units.GetLayerCount(); ++i)
                count += units.GetUnitCountByIndex(location, i);
            lua_pushinteger(L, count);
        }
    } else {
        lua_pushinteger(L, 0);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce6bb0
int32 IUnits::lGetUnitByIndexInPlot(lua_State* L) {
    Unit::Instance* unit = nullptr;
    PlotCoord location;
    int next;
    if (Utility::GetPlotLocation(L, &location, 1, 1, &next)) {
        const int index = luaL_checkinteger(L, next);
        const auto& ids = Context::Globals::GetMap()->GetUnits().GetUnits(location, 0u);
        if (static_cast<uint>(index) < ids.size()) {
            const auto& id = ids.at(index);
            if (id.IsValid()) unit = Context::Globals::GetPlayer(id.GetOwner()).GetUnits().Find(id.GetID());
        }
    }
    IUnit::Push(L, unit);
    return 1;
}

// Linux XP2 RVA 0x2ce6ca0
int32 IUnits::lGetUnitsInPlot(lua_State* L) {
    Unit::InstanceArray result;
    PlotCoord location;
    if (Utility::GetPlotLocation(L, &location, 1, 0, nullptr)) {
        const auto& ids = Context::Globals::GetMap()->GetUnits().GetUnits(location, 0u);
        for (auto it = ids.begin(); it != ids.end(); ++it) {
            if (it->IsValid()) {
                auto* unit = Context::Globals::GetPlayer(it->GetOwner()).GetUnits().Find(it->GetID());
                if (unit) result.push_back(unit);
            }
        }
    }
    lua_createtable(L, result.size(), 0);
    int index = 1;
    for (auto it = result.begin(); it != result.end(); ++it) {
        IUnit::Push(L, *it);
        lua_rawseti(L, -2, index);
        ++index;
    }
    return 1;
}

// Linux XP2 RVA 0x2ce7070
static void Push(lua_State* L, Unit::InstanceArray& units) {
    lua_createtable(L, units.size(), 0);
    int index = 1;
    for (auto it = units.begin(); it != units.end(); ++it) {
        IUnit::Push(L, *it);
        lua_rawseti(L, -2, index);
        ++index;
    }
}

// Linux XP2 RVA 0x2ce6e40
int32 IUnits::lGetUnitsInPlotLayerID(lua_State* L) {
    GetInstance(L, 1);
    Unit::InstanceArray result;
    PlotCoord location;
    int next;
    if (Utility::GetPlotLocation(L, &location, 1, 1, &next)) {
        const int layer = luaL_checkinteger(L, next);
        const auto& units = Context::Globals::GetMap()->GetUnits();
        auto append = [&](const Map::ComponentIDFixedVector& ids) {
            for (auto it = ids.begin(); it != ids.end(); ++it) {
                if (it->IsValid()) {
                    auto* unit = Context::Globals::GetPlayer(it->GetOwner()).GetUnits().Find(it->GetID());
                    if (unit) result.push_back(unit);
                }
            }
        };
        if (layer != -1) {
            append(units.GetUnits(location.x, location.y, layer));
        } else {
            for (int i = 0; i < units.GetLayerCount(); ++i)
                append(units.GetUnitsByIndex(location.x, location.y, i));
        }
    }
    Push(L, result);
    return 1;
}

// Linux XP2 RVA 0x2ce70f0
int32 IUnits::lGetPlayerUnitsInPlot(lua_State* L) {
    Unit::InstanceArray result;
    PlotCoord location;
    int next;
    if (Utility::GetPlotLocation(L, &location, 1, 1, &next)) {
        const auto player = static_cast<PlayerTypes>(luaL_checkinteger(L, next));
        const auto& ids = Context::Globals::GetMap()->GetUnits().GetUnits(location, 0u);
        for (auto it = ids.begin(); it != ids.end(); ++it) {
            if (it->IsValid()) {
                auto* unit = Context::Globals::GetPlayer(it->GetOwner()).GetUnits().Find(it->GetID());
                if (unit && unit->GetOwner() == player) result.push_back(unit);
            }
        }
    }
    Push(L, result);
    return 1;
}

// Linux XP2 RVA 0x2ce7260
int32 IUnits::lGetPlayerUnitsInPlotLayerID(lua_State* L) {
    Unit::InstanceArray result;
    const auto player = static_cast<PlayerTypes>(luaL_checkinteger(L, 1));
    PlotCoord location;
    int next;
    if (Utility::GetPlotLocation(L, &location, 2, 1, &next)) {
        const int layer = luaL_checkinteger(L, next);
        const auto& units = Context::Globals::GetMap()->GetUnits();
        auto append = [&](const Map::ComponentIDFixedVector& ids) {
            for (auto it = ids.begin(); it != ids.end(); ++it) {
                if (it->IsValid()) {
                    auto* unit = Context::Globals::GetPlayer(it->GetOwner()).GetUnits().Find(it->GetID());
                    if (unit && unit->GetOwner() == player) result.push_back(unit);
                }
            }
        };
        if (layer != -1) {
            append(units.GetUnits(location.x, location.y, layer));
        } else {
            for (int i = 0; i < units.GetLayerCount(); ++i)
                append(units.GetUnitsByIndex(location.x, location.y, i));
        }
    }
    Push(L, result);
    return 1;
}

} // namespace GameCore::Lua
