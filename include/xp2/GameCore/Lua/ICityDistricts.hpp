#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class ICityDistricts : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::ICityDistricts, GameCore::City::Districts">> {
public:
    // XP2 declaration 0x2ca30b0
    static const char * GetTypeName();
    // XP2 declaration 0x2ca4720
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ca4940
    // DWARF: static int32 lGetDistrictLocation(lua_State * L);
    static int32_t lGetDistrictLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca49e0
    // DWARF: static int32 lGetDistrict(lua_State * L);
    static int32_t lGetDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca49f0
    // DWARF: static int32 lGetDistrictByType(lua_State * L);
    static int32_t lGetDistrictByType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4a80
    // DWARF: static int32 lGetDistrictByIndex(lua_State * L);
    static int32_t lGetDistrictByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4ad0
    // DWARF: static int32 lGetDistrictByID(lua_State * L);
    static int32_t lGetDistrictByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4b20
    // DWARF: static int32 lGetDistrictAtLocation(lua_State * L);
    static int32_t lGetDistrictAtLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4b90
    // DWARF: static int32 lRemoveDistrict(lua_State * L);
    static int32_t lRemoveDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4c10
    // DWARF: static int32 lSetDistrictPillaged(lua_State * L);
    static int32_t lSetDistrictPillaged(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca4c90
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca4ca0
    // DWARF: static int32 lGetPrereqDistrictPlotID(lua_State * L);
    static int32_t lGetPrereqDistrictPlotID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4cb0
    // DWARF: static int32 lGetNumDistricts(lua_State * L);
    static int32_t lGetNumDistricts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4cc0
    // DWARF: static int32 lGetNumDistrictsOfType(lua_State * L);
    static int32_t lGetNumDistrictsOfType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca4cd0
    // DWARF: static int32 lHasDistrict(lua_State * L);
    static int32_t lHasDistrict(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
