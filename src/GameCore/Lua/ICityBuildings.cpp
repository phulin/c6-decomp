#include "Localization/String.hpp"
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

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca4030
int32 ICityBuildings::lGetBuildingNameOverride(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        const auto value = lua_tointeger(L, 2);
        Localization::String string;
        if (instance->GetBuildingNameOverride(static_cast<GameCore::BuildingTypes>(value), string)) {
            lua_pushstring(L, string.toUTF8());
            return 1;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
