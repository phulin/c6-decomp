#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/ICityGrowth.hpp"

namespace GameCore::Cache::Lua::XP1 {

class ICityGrowth : public GameCore::Cache::Lua::ICityGrowth {
public:
    // XP2 declaration 0x280ddd0
    static void Register(lua_State * L);
    // XP2 declaration 0x280de40
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x280deb0
    ICityGrowth();
protected:
    // XP2 declaration 0x280ded0
    static int32_t lGetLoyaltyGrowthModifier(lua_State * L);
    // XP2 declaration 0x280dee0
    static int32_t lGetAmenitiesFromGovernors(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
