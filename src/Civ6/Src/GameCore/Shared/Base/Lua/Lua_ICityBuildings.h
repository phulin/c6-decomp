#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Buildings; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICityBuildings : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings> {
public:
    // XP2 declaration 0x2ca3df0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca40e0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca3080
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca3f90
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x2ca40f0
    static int32 lHasBuilding(lua_State * L);
    // XP2 declaration 0x2ca3fc0
    static int32 lSetBuildingLocation(lua_State * L);
    // XP2 declaration 0x2ca4100
    static int32 lGetBuildingLocation(lua_State * L);
    // XP2 declaration 0x2ca4110
    static int32 lRemoveBuilding(lua_State * L);
    // XP2 declaration 0x2ca4120
    static int32 lIsPillaged(lua_State * L);
    // XP2 declaration 0x2ca4130
    static int32 lSetPillaged(lua_State * L);
    // XP2 declaration 0x2ca4140
    static int32 lGetBuildingMaintenance(lua_State * L);
    // XP2 declaration 0x2ca4030
    static int32 lGetBuildingNameOverride(lua_State * L);
};

} // namespace GameCore::Lua
