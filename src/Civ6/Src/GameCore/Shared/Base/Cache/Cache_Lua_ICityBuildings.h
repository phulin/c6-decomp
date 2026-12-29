#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Buildings; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityBuildings : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings> {
public:
    // XP2 declaration 0x2775ab0
    static void Register(lua_State * L);
    // XP2 declaration 0x2775b30
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2775b20
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e20
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2775e30
    static int32 lGetBuildingsAtLocation(lua_State * L);
    // XP2 declaration 0x2775e00
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x2776090
    static int32 lHasBuilding(lua_State * L);
    // XP2 declaration 0x2775f20
    static int32 lIsPillaged(lua_State * L);
    // XP2 declaration 0x27760a0
    static int32 lGetNumGreatWorkSlots(lua_State * L);
    // XP2 declaration 0x27760b0
    static int32 lGetGreatWorkInSlot(lua_State * L);
    // XP2 declaration 0x27760c0
    static int32 lGetGreatWorkSlotType(lua_State * L);
    // XP2 declaration 0x27760d0
    static int32 lGetGreatWorkTypeFromIndex(lua_State * L);
    // XP2 declaration 0x27760e0
    static int32 lGetPlayerFromIndex(lua_State * L);
    // XP2 declaration 0x27760f0
    static int32 lGetTurnFromIndex(lua_State * L);
    // XP2 declaration 0x2776100
    static int32 lGetCreatorNameFromIndex(lua_State * L);
    // XP2 declaration 0x2776110
    static int32 lIsBuildingThemedCorrectly(lua_State * L);
    // XP2 declaration 0x2776120
    static int32 lGetBuildingYieldFromGreatWorks(lua_State * L);
    // XP2 declaration 0x2776130
    static int32 lGetBuildingTourismFromGreatWorks(lua_State * L);
    // XP2 declaration 0x2775f70
    static int32 lGetBuildingMaintenance(lua_State * L);
    // XP2 declaration 0x2775fc0
    static int32 lGetBuildingNameOverride(lua_State * L);
};

} // namespace GameCore::Cache::Lua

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
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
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
