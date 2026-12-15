#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityBuildings : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ca3f90
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x2ca3fc0
    static int32_t lSetBuildingLocation(lua_State * L);
    // XP2 declaration 0x2ca4030
    static int32_t lGetBuildingNameOverride(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
protected:
    // XP2 declaration 0x2ca40f0
    static int32_t lHasBuilding(lua_State * L);
    // XP2 declaration 0x2ca4100
    static int32_t lGetBuildingLocation(lua_State * L);
    // XP2 declaration 0x2ca4110
    static int32_t lRemoveBuilding(lua_State * L);
    // XP2 declaration 0x2ca4120
    static int32_t lIsPillaged(lua_State * L);
    // XP2 declaration 0x2ca4130
    static int32_t lSetPillaged(lua_State * L);
    // XP2 declaration 0x2ca4140
    static int32_t lGetBuildingMaintenance(lua_State * L);
};

} // namespace GameCore::Lua
