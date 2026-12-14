#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/ICityGrowth.hpp"

namespace xp2::GameCore::Cache::Lua::XP1 {

class ICityGrowth : public GameCore::Cache::Lua::ICityGrowth {
public:
    // XP2 declaration 0x280ddd0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280de40
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x280deb0
    ICityGrowth();
protected:
    // XP2 declaration 0x280ded0
    // DWARF: static int32 lGetLoyaltyGrowthModifier(lua_State * L);
    static int32_t lGetLoyaltyGrowthModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280dee0
    // DWARF: static int32 lGetAmenitiesFromGovernors(lua_State * L);
    static int32_t lGetAmenitiesFromGovernors(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua::XP1
