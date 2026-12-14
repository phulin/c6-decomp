#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/ICity.hpp"

namespace xp2::GameCore::Cache::Lua::XP1 {

class ICity : public GameCore::Cache::Lua::ICity {
public:
    // XP2 declaration 0x280d800
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280d870
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x280d940
    // DWARF: static int32 lGetCulturalIdentity(lua_State * L);
    static int32_t lGetCulturalIdentity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280d970
    // DWARF: static int32 lGetLoyaltyAdvice(lua_State * L);
    static int32_t lGetLoyaltyAdvice(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280d9e0
    // DWARF: static int32 lGetAssignedGovernor(lua_State * L);
    static int32_t lGetAssignedGovernor(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280da60
    // DWARF: static int32 lGetAllAssignedGovernors(lua_State * L);
    static int32_t lGetAllAssignedGovernors(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x280db30
    ICity();
};

} // namespace xp2::GameCore::Cache::Lua::XP1
