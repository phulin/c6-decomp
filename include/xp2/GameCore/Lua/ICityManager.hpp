#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class ICityManager : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Lua::ICityManager, GameCore::City::Manager">> {
public:
    // XP2 declaration 0x2ca57e0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5850
    // DWARF: static GameCore::City::Manager * GetInstance(lua_State *, int);
    static GameCore::City::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ca5860
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca5950
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5a00
    // DWARF: static int32 lGetCityAt(lua_State * L);
    static int32_t lGetCityAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5a60
    // DWARF: static int32 lDestroyCity(lua_State * L);
    static int32_t lDestroyCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5b30
    // DWARF: static int32 lTransferCity(lua_State * L);
    static int32_t lTransferCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5ba0
    // DWARF: static int32 lTransferCityToFreeCities(lua_State * L);
    static int32_t lTransferCityToFreeCities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5c00
    // DWARF: static int32 lSetAsCapital(lua_State * L);
    static int32_t lSetAsCapital(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5c30
    // DWARF: static int32 lSetAsOriginalCapital(lua_State * L);
    static int32_t lSetAsOriginalCapital(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5c60
    // DWARF: static int32 lGetDistrict(lua_State * L);
    static int32_t lGetDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5d10
    // DWARF: static int32 lGetDistrictAt(lua_State * L);
    static int32_t lGetDistrictAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5d70
    // DWARF: static int32 lDestroyDistrict(lua_State * L);
    static int32_t lDestroyDistrict(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca5e40
    ICityManager();
    // XP2 declaration 0x2ca5f50
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
