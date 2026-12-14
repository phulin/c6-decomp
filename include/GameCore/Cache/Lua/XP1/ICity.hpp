#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"

namespace GameCore::Cache::Lua::XP1 {

class ICity : public GameCore::Cache::Lua::ICity {
public:
    // XP2 declaration 0x280d800
    static void Register(lua_State * L);
    // XP2 declaration 0x280d870
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280d940
    static int32_t lGetCulturalIdentity(lua_State * L);
    // XP2 declaration 0x280d970
    static int32_t lGetLoyaltyAdvice(lua_State * L);
    // XP2 declaration 0x280d9e0
    static int32_t lGetAssignedGovernor(lua_State * L);
    // XP2 declaration 0x280da60
    static int32_t lGetAllAssignedGovernors(lua_State * L);
public:
    // XP2 declaration 0x280db30
    ICity();
};

} // namespace GameCore::Cache::Lua::XP1
