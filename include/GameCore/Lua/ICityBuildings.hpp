#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityBuildings : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings> {
public:
    // Linux XP2 RVA 0x2ca3080
    static const char* GetTypeName() { return "CityBuildings"; }
    // XP2 declaration 0x2ca3df0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ca3f90
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x2ca3fc0
    static int32_t lSetBuildingLocation(lua_State * L);
    // XP2 declaration 0x2ca4030
    static int32_t lGetBuildingNameOverride(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca40e0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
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
