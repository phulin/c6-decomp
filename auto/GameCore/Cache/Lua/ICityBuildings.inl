#pragma once
#include "GameCore/Cache/Lua/ICityBuildings.hpp"
namespace GameCore::Cache::Lua {
inline const char * ICityBuildings::GetTypeName() { return "CacheCityBuildings"; }
}
#include "lua_State.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/Lua/API.hpp"
#include "Types/Vector.inl"
#include "Localization/String.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Lua/MethodWrapper.inl"
namespace GameCore::Cache::Lua {
inline void ICityBuildings::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetBuildingNameOverride(lua_State* L) {
    auto* buildings = GetInstance(L, 1, true);
    if (buildings) {
        const auto building = static_cast<BuildingTypes>(lua_tointeger(L, 2));
        Localization::String name;
        if (buildings->GetBuildingNameOverride(building, name)) {
            const char* text = name.toUTF8();
            lua_pushstring(L, text);
            return 1;
        }
    }
    return 0;
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lHasBuilding(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::HasBuilding);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetNumGreatWorkSlots(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetNumGreatWorkSlots);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetGreatWorkInSlot(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetGreatWorkInSlot);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetGreatWorkSlotType(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetGreatWorkSlotType);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetGreatWorkTypeFromIndex(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetGreatWorkTypeFromIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetPlayerFromIndex(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetPlayerFromIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetTurnFromIndex(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetTurnFromIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetCreatorNameFromIndex(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetCreatorNameFromIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lIsBuildingThemedCorrectly(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::IsBuildingThemedCorrectly);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetBuildingYieldFromGreatWorks(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetBuildingYieldFromGreatWorks);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityBuildings::lGetBuildingTourismFromGreatWorks(lua_State* L) {
    return BasicLuaMethod(L, &City::Buildings::GetBuildingTourismFromGreatWorks);
}
}
