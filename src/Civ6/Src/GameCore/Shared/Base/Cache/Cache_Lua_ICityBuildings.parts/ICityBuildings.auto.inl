#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildings.h"
namespace GameCore::Cache::Lua {
inline const char * ICityBuildings::GetTypeName() { return "CacheCityBuildings"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.parts/MethodWrapper.inl"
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
