namespace GameCore::Unit {

 class Instance;

} // namespace GameCore::Unit

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Lua {

using TempUnitArray = ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance *, 8, 1, 51> >;

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnits.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce6850
Map::UnitContainer* IUnits::GetInstance(lua_State*, int) {
    return const_cast<Map::UnitContainer*>(&Context::Globals::GetMap()->GetUnits());
}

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

// Linux XP2 RVA 0x2ce6910
int32 IUnits::lAreUnitsInPlot(lua_State* L) {
    PlotCoord location;
    if (Utility::GetPlotLocation(L, &location, 1, 0, nullptr))
        lua_pushboolean(L, Context::Globals::GetMap()->GetUnits().GetUnitCount(location) > 0);
    else
        lua_pushboolean(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2ce6980
int32 IUnits::lAreUnitsInPlotLayerID(lua_State* L) {
    PlotCoord kLocation;
    int iNextParamIndex;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 1, &iNextParamIndex)) {
        const uint uiLayerID = luaL_checkinteger(L, iNextParamIndex);
        if (uiLayerID != -1) {
            lua_pushboolean(L, Context::Globals::GetMap()->GetUnits().GetUnitCount(kLocation, uiLayerID) > 0);
        } else {
            const Map::UnitContainer& kUnits = Context::Globals::GetMap()->GetUnits();
            int iCount = 0;
            for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
                iCount += kUnits.GetUnitCountByIndex(kLocation, iLayerIndex);
            }
            lua_pushboolean(L, iCount > 0);
        }
    } else {
        lua_pushboolean(L, 0);
    }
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

// Linux XP2 RVA 0x2ce6ad0
int32 IUnits::lGetUnitCountInPlotLayerID(lua_State* L) {
    PlotCoord kLocation;
    int iNextParamIndex;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 1, &iNextParamIndex)) {
        const uint uiLayerID = luaL_checkinteger(L, iNextParamIndex);
        if (uiLayerID != -1) {
            lua_pushinteger(L, Context::Globals::GetMap()->GetUnits().GetUnitCount(kLocation, uiLayerID));
        } else {
            const Map::UnitContainer& kUnits = Context::Globals::GetMap()->GetUnits();
            int iCount = 0;
            for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
                iCount += kUnits.GetUnitCountByIndex(kLocation, iLayerIndex);
            }
            lua_pushinteger(L, iCount);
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
            if (id.IsValid()) {
                auto& kPlayer = Context::Globals::GetPlayer(id.GetOwner());
                unit = kPlayer.GetUnits().Find(id.GetID());
            }
        }
    }
    IUnit::Push(L, unit);
    return 1;
}

// Linux XP2 RVA 0x2ce6ca0
int32 IUnits::lGetUnitsInPlot(lua_State* L) {
    Unit::InstanceArray kTempArray;
    PlotCoord kLocation;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 0, nullptr)) {
        const Map::UnitContainer& kUnits = Context::Globals::GetMap()->GetUnits();
        const Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnits(kLocation, 0u);
        for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
            if (itr->IsValid()) {
                const Player::Instance& kPlayer = Context::Globals::GetPlayer(itr->GetOwner());
                Unit::Instance* pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                if (pkUnit) kTempArray.push_back(pkUnit);
            }
        }
    }

    lua_createtable(L, kTempArray.size(), 0);
    int i = 1;
    for (auto itr = kTempArray.begin(); itr != kTempArray.end(); ++itr) {
        IUnit::Push(L, *itr);
        lua_rawseti(L, -2, i++);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce6e40
int32 IUnits::lGetUnitsInPlotLayerID(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1);

    Unit::InstanceArray kTempArray;
    int iNextParamIndex;
    PlotCoord kLocation;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 1, &iNextParamIndex)) {
        const uint uiLayer = luaL_checkinteger(L, iNextParamIndex);
        const Map::UnitContainer& kUnits = Context::Globals::GetMap()->GetUnits();
        if (uiLayer != -1) {
            const Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnits(kLocation.x, kLocation.y, uiLayer);
            for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                if (itr->IsValid()) {
                    const Player::Instance& kPlayer = Context::Globals::GetPlayer(itr->GetOwner());
                    Unit::Instance* pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                    if (pkUnit) kTempArray.push_back(pkUnit);
                }
            }
        } else {
            for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
                const Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnitsByIndex(kLocation.x, kLocation.y, iLayerIndex);
                for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                    if (itr->IsValid()) {
                        const Player::Instance& kPlayer = Context::Globals::GetPlayer(itr->GetOwner());
                        Unit::Instance* pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                        if (pkUnit) kTempArray.push_back(pkUnit);
                    }
                }
            }
        }
    }

    Push(L, kTempArray);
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
