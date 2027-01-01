namespace GameCore::Cache::Unit {

class Instance;

} // namespace GameCore::Cache::Unit

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

using TempUnitArray = ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::DefaultInline<Unit::Instance*, 8, 1, 51>>;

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

// Linux XP2 RVA 0x27b5b40
static void Push(lua_State* L, TempUnitArray& kTempArray) {
    lua_createtable(L, kTempArray.size(), 0);
    int i = 1;
    for (auto itr = kTempArray.begin(); itr != kTempArray.end(); ++itr) {
        IUnit::Push(L, *itr);
        lua_rawseti(L, -2, i++);
    }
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
int32 IUnits::lAreUnitsInPlotLayerID(lua_State* L) {
    PlotCoord kLocation;
    int iNextParamIndex;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 1, &iNextParamIndex)) {
        const uint uiLayerID = luaL_checkinteger(L, iNextParamIndex);
        if (uiLayerID != -1) {
            lua_pushboolean(L, Context::GetMap().GetUnits().GetUnitCount(kLocation, uiLayerID) > 0);
        } else {
            const Map::UnitContainer& kUnits = Context::GetMap().GetUnits();
            const GameCore::Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnits(kLocation, 0u);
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

// Linux XP2 RVA 0x27b4e70
int32 IUnits::lGetUnitCountInPlot(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr))
        lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetUnits().GetUnitCount(plotCoord));
    else
        lua_pushinteger(L, 0);
    return 1;
}

// Linux XP2 RVA 0x27b4ee0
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

// Linux XP2 RVA 0x27b4fd0
int32 IUnits::lGetUnitsInPlot(lua_State* L) {
    TempUnitArray kTempArray;
    PlotCoord kLocation;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 0, nullptr)) {
        const Map::UnitContainer& kUnits = Context::GetMap().GetUnits();
        const GameCore::Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnits(kLocation, 0u);
        for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
            if (itr->IsValid()) {
                const Player::Instance& kPlayer = Context::GetPlayer(itr->GetOwner());
                Unit::Instance* pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                if (pkUnit) kTempArray.push_back(pkUnit);
            }
        }
    }

    Push(L, kTempArray);
    return 1;
}

// Linux XP2 RVA 0x27b5110
int32 IUnits::lGetPlayerUnitsInPlot(lua_State* L) {
    TempUnitArray kTempArray;
    const PlayerTypes ePlayer = static_cast<PlayerTypes>(luaL_checkinteger(L, 1));
    PlotCoord kLocation;
    if (Utility::GetPlotLocation(L, &kLocation, 2, 0, nullptr)) {
        const Map::UnitContainer& kUnits = Context::GetMap().GetUnits();
        const GameCore::Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnits(kLocation, 0u);
        for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
            if (itr->IsValid()) {
                const Player::Instance& kPlayer = Context::GetPlayer(itr->GetOwner());
                Unit::Instance* pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                if (pkUnit && pkUnit->GetOwner() == ePlayer) kTempArray.push_back(pkUnit);
            }
        }
    }

    Push(L, kTempArray);
    return 1;
}

// Linux XP2 RVA 0x27b5260
int32 IUnits::lGetPlayerUnitsInPlotLayerID(lua_State* L) {
    TempUnitArray kTempArray;
    const PlayerTypes ePlayer = static_cast<PlayerTypes>(luaL_checkinteger(L, 1));
    int iNextParamIndex;
    PlotCoord kLocation;
    if (Utility::GetPlotLocation(L, &kLocation, 2, 1, &iNextParamIndex)) {
        const uint uiLayer = luaL_checkinteger(L, iNextParamIndex);
        const Map::UnitContainer& kUnits = Context::GetMap().GetUnits();
        if (uiLayer != -1) {
            const GameCore::Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnits(kLocation.x, kLocation.y, uiLayer);
            for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                if (itr->IsValid()) {
                    const Player::Instance& kPlayer = Context::GetPlayer(itr->GetOwner());
                    Unit::Instance* pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                    if (pkUnit && pkUnit->GetOwner() == ePlayer) kTempArray.push_back(pkUnit);
                }
            }
        } else {
            for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
                const GameCore::Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnitsByIndex(kLocation.x, kLocation.y, iLayerIndex);
                for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                    if (itr->IsValid()) {
                        const Player::Instance& kPlayer = Context::GetPlayer(itr->GetOwner());
                        Unit::Instance* pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                        if (pkUnit && pkUnit->GetOwner() == ePlayer) kTempArray.push_back(pkUnit);
                    }
                }
            }
        }
    }

    Push(L, kTempArray);
    return 1;
}

// Linux XP2 RVA 0x27b54b0
int32 IUnits::lGetUnitsInPlotLayerID(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1);

    TempUnitArray kTempArray;
    int iNextParamIndex;
    PlotCoord kLocation;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 1, &iNextParamIndex)) {
        const uint uiLayer = luaL_checkinteger(L, iNextParamIndex);
        const Map::UnitContainer& kUnits = Context::GetMap().GetUnits();
        if (uiLayer != -1) {
            const GameCore::Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnits(kLocation.x, kLocation.y, uiLayer);
            for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                if (itr->IsValid()) {
                    const Player::Instance& kPlayer = Context::GetPlayer(itr->GetOwner());
                    Unit::Instance* pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                    if (pkUnit) kTempArray.push_back(pkUnit);
                }
            }
        } else {
            for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
                const GameCore::Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnitsByIndex(kLocation.x, kLocation.y, iLayerIndex);
                for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                    if (itr->IsValid()) {
                        const Player::Instance& kPlayer = Context::GetPlayer(itr->GetOwner());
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

// Linux XP2 RVA 0x27b56e0
int32 IUnits::lGetUnitsInPlotLayerIndex(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1);

    TempUnitArray kTempArray;
    int iNextParamIndex;
    PlotCoord kLocation;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 1, &iNextParamIndex)) {
        const int iWantLayerIndex = luaL_checkinteger(L, iNextParamIndex);
        const Map::UnitContainer& kUnits = Context::GetMap().GetUnits();
        if (iWantLayerIndex != -1) {
            if (iWantLayerIndex >= 0 && iWantLayerIndex < kUnits.GetLayerCount()) {
                const GameCore::Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnitsByIndex(kLocation.x, kLocation.y, iWantLayerIndex);
                for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                    if (itr->IsValid()) {
                        const Player::Instance& kPlayer = Context::GetPlayer(itr->GetOwner());
                        Unit::Instance* pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                        if (pkUnit) kTempArray.push_back(pkUnit);
                    }
                }
            }
        } else {
            for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
                const GameCore::Map::ComponentIDFixedVector& kUnitList = kUnits.GetUnitsByIndex(kLocation.x, kLocation.y, iLayerIndex);
                for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                    if (itr->IsValid()) {
                        const Player::Instance& kPlayer = Context::GetPlayer(itr->GetOwner());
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

// Linux XP2 RVA 0x27b5920
int32 IUnits::lGetUnitCountInPlotLayerID(lua_State* L) {
    PlotCoord kLocation;
    int iNextParamIndex;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 1, &iNextParamIndex)) {
        const uint uiLayerID = luaL_checkinteger(L, iNextParamIndex);
        if (uiLayerID != -1) {
            lua_pushinteger(L, Context::GetMap().GetUnits().GetUnitCount(kLocation, uiLayerID));
        } else {
            const Map::UnitContainer& kUnits = Context::GetMap().GetUnits();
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

// Linux XP2 RVA 0x27b5a00
int32 IUnits::lGetUnitCountInPlotLayerIndex(lua_State* L) {
    PlotCoord kLocation;
    int iNextParamIndex;
    if (Utility::GetPlotLocation(L, &kLocation, 1, 1, &iNextParamIndex)) {
        const int iWantLayerIndex = luaL_checkinteger(L, iNextParamIndex);
        const Map::UnitContainer& kUnits = Context::GetMap().GetUnits();
        if (iWantLayerIndex != -1) {
            if (iWantLayerIndex >= 0 && iWantLayerIndex < kUnits.GetLayerCount())
                lua_pushinteger(L, Context::GetMap().GetUnits().GetUnitCountByIndex(kLocation, iWantLayerIndex));
            else
                lua_pushinteger(L, 0);
        } else {
            const Map::UnitContainer& kUnits = Context::GetMap().GetUnits();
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

// Linux XP2 RVA 0x27b5b10
int32 IUnits::lGetLayerCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetLayerCount());
    return 1;
}

} // namespace GameCore::Cache::Lua
