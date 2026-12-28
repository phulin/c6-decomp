#include "GameCore/City/Buildings.inl"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/ICityBuildings.hpp"
#include "GameCore/City/Buildings.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/ICityBuildings.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca3080
const char * ICityBuildings::GetTypeName() { return "CityBuildings"; }

// Linux XP2 RVA 0x2ca40e0
void ICityBuildings::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca3df0
void ICityBuildings::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lHasBuilding, 0, "lHasBuilding", 0);
    lua_setfield(L, t, "HasBuilding");
    hks_pushnamedcclosure(L, lSetBuildingLocation, 0, "lSetBuildingLocation", 0);
    lua_setfield(L, t, "SetBuildingLocation");
    hks_pushnamedcclosure(L, lGetBuildingLocation, 0, "lGetBuildingLocation", 0);
    lua_setfield(L, t, "GetBuildingLocation");
    hks_pushnamedcclosure(L, lRemoveBuilding, 0, "lRemoveBuilding", 0);
    lua_setfield(L, t, "RemoveBuilding");
    hks_pushnamedcclosure(L, lIsPillaged, 0, "lIsPillaged", 0);
    lua_setfield(L, t, "IsPillaged");
    hks_pushnamedcclosure(L, lSetPillaged, 0, "lSetPillaged", 0);
    lua_setfield(L, t, "SetPillaged");
    hks_pushnamedcclosure(L, lGetBuildingMaintenance, 0, "lGetBuildingMaintenance", 0);
    lua_setfield(L, t, "GetBuildingMaintenance");
    hks_pushnamedcclosure(L, lGetBuildingNameOverride, 0, "lGetBuildingNameOverride", 0);
    lua_setfield(L, t, "GetBuildingNameOverride");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca4100
int32 ICityBuildings::lGetBuildingLocation(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::GetBuildingLocation);
}

// Linux XP2 RVA 0x2ca4140
int32 ICityBuildings::lGetBuildingMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::GetBuildingMaintenance);
}

// Linux XP2 RVA 0x2ca40f0
int32 ICityBuildings::lHasBuilding(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::HasBuilding);
}

// Linux XP2 RVA 0x2ca4120
int32 ICityBuildings::lIsPillaged(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::IsPillaged);
}

// Linux XP2 RVA 0x2ca4110
int32 ICityBuildings::lRemoveBuilding(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::RemoveBuilding);
}

// Linux XP2 RVA 0x2ca4130
int32 ICityBuildings::lSetPillaged(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Buildings::SetPillaged);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca3f90
int32 ICityBuildings::lGetCity(lua_State * L) {
    GameCore::Lua::ICity::Push(L, &GetInstance(L, 1, true)->EditCity());
    return 1;
}

// Linux XP2 RVA 0x2ca3fc0
int32 ICityBuildings::lSetBuildingLocation(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        const auto value = lua_tointeger(L, 2);
        int intValue;
        if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 3, 0, nullptr)) {
            instance->SetBuildingLocation(static_cast<GameCore::BuildingTypes>(value), intValue);
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
