#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityDistricts : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts> {
public:
    // Linux XP2 RVA 0x2ca30b0
    static const char* GetTypeName() { return "CityDistricts"; }
    // XP2 declaration 0x2ca4720
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ca4940
    static int32_t lGetDistrictLocation(lua_State * L);
    // XP2 declaration 0x2ca49e0
    static int32_t lGetDistrict(lua_State * L);
    // XP2 declaration 0x2ca49f0
    static int32_t lGetDistrictByType(lua_State * L);
    // XP2 declaration 0x2ca4a80
    static int32_t lGetDistrictByIndex(lua_State * L);
    // XP2 declaration 0x2ca4ad0
    static int32_t lGetDistrictByID(lua_State * L);
    // XP2 declaration 0x2ca4b20
    static int32_t lGetDistrictAtLocation(lua_State * L);
    // XP2 declaration 0x2ca4b90
    static int32_t lRemoveDistrict(lua_State * L);
    // XP2 declaration 0x2ca4c10
    static int32_t lSetDistrictPillaged(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca4c90
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2ca4ca0
    static int32_t lGetPrereqDistrictPlotID(lua_State * L);
    // XP2 declaration 0x2ca4cb0
    static int32_t lGetNumDistricts(lua_State * L);
    // XP2 declaration 0x2ca4cc0
    static int32_t lGetNumDistrictsOfType(lua_State * L);
    // XP2 declaration 0x2ca4cd0
    static int32_t lHasDistrict(lua_State * L);
};

} // namespace GameCore::Lua
