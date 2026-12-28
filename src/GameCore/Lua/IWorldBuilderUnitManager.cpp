#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/WorldBuilder/Unit/Functions.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Lua/IWorldBuilderUnitManager.hpp"
#include "GameCore/WorldBuilder/Unit/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d42210
const char * IWorldBuilderUnitManager::GetTypeName() { return "WorldBuilderUnitManager"; }

// Linux XP2 RVA 0x2d48140
void IWorldBuilderUnitManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d480f0
int32 IWorldBuilderUnitManager::lRemoveAll(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::WorldBuilder::Unit::Manager::GetInstance().RemoveAll(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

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
            auto& instance = GameCore::WorldBuilder::Unit::Manager::GetInstance();
            instance.Remove(unitID);
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
