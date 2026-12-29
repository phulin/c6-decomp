#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderUnitManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderUnitManager.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d47db0
void IWorldBuilderUnitManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCreate, 0, "lCreate", 0);
    lua_setfield(L, t, "Create");
    hks_pushnamedcclosure(L, lRemove, 0, "lRemove", 0);
    lua_setfield(L, t, "Remove");
    hks_pushnamedcclosure(L, lRemoveAt, 0, "lRemoveAt", 0);
    lua_setfield(L, t, "RemoveAt");
    hks_pushnamedcclosure(L, lRemoveAll, 0, "lRemoveAll", 0);
    lua_setfield(L, t, "RemoveAll");
}

// Linux XP2 RVA 0x2d480f0
int32 IWorldBuilderUnitManager::lRemoveAll(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::WorldBuilder::Unit::Manager::GetInstance().RemoveAll(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d47e70
int32 IWorldBuilderUnitManager::lCreate(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 4) {
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
        const auto value = lua_tointeger(L, 3);
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 4, 0, nullptr)) {
            auto& instance = GameCore::WorldBuilder::Unit::Manager::GetInstance();
            auto create = instance.Create(static_cast<GameCore::UnitTypes>(numberOrHash), static_cast<GameCore::PlayerTypes>(value), plotCoord);
            if (create.IsValid()) {
                lua_pushinteger(L, static_cast<int>(create.GetPlayer()));
                lua_pushinteger(L, create.GetID());
                return 2;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d47f60
int32 IWorldBuilderUnitManager::lRemove(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        auto unitID = GameCore::Lua::Utility::GetUnitID(L, 2, 0, nullptr);
        if (unitID.IsValid()) {
            GameCore::WorldBuilder::Unit::Manager::GetInstance().Remove(unitID);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d48140
void IWorldBuilderUnitManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
