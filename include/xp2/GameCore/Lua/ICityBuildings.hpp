#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class ICityBuildings : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::ICityBuildings, GameCore::City::Buildings">> {
public:
    // XP2 declaration 0x2ca3080
    static const char * GetTypeName();
    // XP2 declaration 0x2ca3df0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ca3f90
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca3fc0
    // DWARF: static int32 lSetBuildingLocation(lua_State * L);
    static int32_t lSetBuildingLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4030
    // DWARF: static int32 lGetBuildingNameOverride(lua_State * L);
    static int32_t lGetBuildingNameOverride(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca40e0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca40f0
    // DWARF: static int32 lHasBuilding(lua_State * L);
    static int32_t lHasBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4100
    // DWARF: static int32 lGetBuildingLocation(lua_State * L);
    static int32_t lGetBuildingLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4110
    // DWARF: static int32 lRemoveBuilding(lua_State * L);
    static int32_t lRemoveBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4120
    // DWARF: static int32 lIsPillaged(lua_State * L);
    static int32_t lIsPillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4130
    // DWARF: static int32 lSetPillaged(lua_State * L);
    static int32_t lSetPillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4140
    // DWARF: static int32 lGetBuildingMaintenance(lua_State * L);
    static int32_t lGetBuildingMaintenance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
