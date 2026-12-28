#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/WorldBuilder/City/Functions.hpp"
#include "auto/GameCore/Requirements/Results.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/WorldBuilder/ValueEntry.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/WorldBuilder/ValueEntry.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/IInstance.inl"
#include "auto/Data/TypedVariant.inl"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/IWorldBuilderCityManager.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/WorldBuilder/City/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IWorldBuilderCityManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3fb70
void IWorldBuilderCityManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2d40390
const char * IWorldBuilderCityManager::GetTypeName() { return "WorldBuilderCityManager"; }

// Linux XP2 RVA 0x2d3ecd0
void IWorldBuilderCityManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lCreate, 0, "lCreate", 0);
    lua_setfield(L, t, "Create");
    hks_pushnamedcclosure(L, lRemove, 0, "lRemove", 0);
    lua_setfield(L, t, "Remove");
    hks_pushnamedcclosure(L, lRemoveAt, 0, "lRemoveAt", 0);
    lua_setfield(L, t, "RemoveAt");
    hks_pushnamedcclosure(L, lRemoveAll, 0, "lRemoveAll", 0);
    lua_setfield(L, t, "RemoveAll");
    hks_pushnamedcclosure(L, lSetPlotOwner, 0, "lSetPlotOwner", 0);
    lua_setfield(L, t, "SetPlotOwner");
    hks_pushnamedcclosure(L, lGetPlotOwner, 0, "lGetPlotOwner", 0);
    lua_setfield(L, t, "GetPlotOwner");
    hks_pushnamedcclosure(L, lCreateBuilding, 0, "lCreateBuilding", 0);
    lua_setfield(L, t, "CreateBuilding");
    hks_pushnamedcclosure(L, lRemoveBuilding, 0, "lRemoveBuilding", 0);
    lua_setfield(L, t, "RemoveBuilding");
    hks_pushnamedcclosure(L, lCreateDistrict, 0, "lCreateDistrict", 0);
    lua_setfield(L, t, "CreateDistrict");
    hks_pushnamedcclosure(L, lRemoveDistrict, 0, "lRemoveDistrict", 0);
    lua_setfield(L, t, "RemoveDistrict");
    hks_pushnamedcclosure(L, lGetCityValue, 0, "lGetCityValue", 0);
    lua_setfield(L, t, "GetCityValue");
    hks_pushnamedcclosure(L, lSetCityValue, 0, "lSetCityValue", 0);
    lua_setfield(L, t, "SetCityValue");
    hks_pushnamedcclosure(L, lGetDistrictValue, 0, "lGetDistrictValue", 0);
    lua_setfield(L, t, "GetDistrictValue");
    hks_pushnamedcclosure(L, lSetDistrictValue, 0, "lSetDistrictValue", 0);
    lua_setfield(L, t, "SetDistrictValue");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3f1c0
int32 IWorldBuilderCityManager::lRemoveAll(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::WorldBuilder::City::Manager::GetInstance().RemoveAll(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3f000
int32 IWorldBuilderCityManager::lCreate(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        const auto value = lua_tointeger(L, 2);
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 3, 0, nullptr)) {
            auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
            auto create = instance.Create(static_cast<GameCore::PlayerTypes>(value), plotCoord);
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

// Linux XP2 RVA 0x2d3f3f0
int32 IWorldBuilderCityManager::lCreateBuilding(lua_State * L) {
    bool result;
    GetInstance(L, 1, true);
    GameCore::Requirements::Results results;
    auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 2, nullptr);
    if (cityID.IsValid()) {
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        const auto value = lua_tointeger(L, 4);
        GameCore::PlotCoord plotCoord;
        if (lua_gettop(L) >= 5) GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 5, 0, nullptr);
        auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
        result = instance.CreateBuilding(cityID, static_cast<GameCore::BuildingTypes>(numberOrHash), value, plotCoord, &results);
    } else {
        result = false;
    }
    lua_pushboolean(L, result);
    PushRequirementsResults(L, &results);
    return 2;
}

// Linux XP2 RVA 0x2d3f570
int32 IWorldBuilderCityManager::lCreateDistrict(lua_State * L) {
    bool result;
    GetInstance(L, 1, true);
    GameCore::Requirements::Results results;
    auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 2, nullptr);
    if (cityID.IsValid()) {
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        const auto value = lua_tointeger(L, 4);
        GameCore::PlotCoord plotCoord;
        if (lua_gettop(L) >= 5) GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 5, 0, nullptr);
        auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
        result = instance.CreateDistrict(cityID, static_cast<GameCore::DistrictTypes>(numberOrHash), value, plotCoord, &results);
    } else {
        result = false;
    }
    lua_pushboolean(L, result);
    PushRequirementsResults(L, &results);
    return 2;
}

// Linux XP2 RVA 0x2d3ef70
int32 IWorldBuilderCityManager::lGetCity(lua_State * L) {
    if (lua_gettop(L) == 3) {
        GameCore::Player::ComponentID componentID;
        componentID.SetPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        componentID.SetID(lua_tointeger(L, 3));
        if (componentID.IsValid()) {
            auto* city = GameCore::City::CManager::EditCity(componentID);
            if (city) {
                GameCore::Lua::ICity::Push(L, city);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3f0d0
int32 IWorldBuilderCityManager::lRemove(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 0, nullptr);
        if (cityID.IsValid()) {
            auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
            instance.Remove(cityID);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3f140
int32 IWorldBuilderCityManager::lRemoveAt(lua_State * L) {
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
            auto* cityAt = GameCore::City::CManager::GetCityAt(plotCoord);
            if (cityAt) {
                auto& instance = GameCore::WorldBuilder::City::Manager::GetInstance();
                instance.Remove(cityAt->GetComponentID());
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3f4e0
int32 IWorldBuilderCityManager::lRemoveBuilding(lua_State * L) {
    GetInstance(L, 1, true);
    auto cityID = GameCore::Lua::Utility::GetCityID(L, 2, 1, nullptr);
    lua_pushboolean(L, cityID.IsValid() && GameCore::WorldBuilder::City::Manager::GetInstance().RemoveBuilding(cityID, static_cast<GameCore::BuildingTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 3))));
    return 1;
}

} // namespace GameCore::Lua
