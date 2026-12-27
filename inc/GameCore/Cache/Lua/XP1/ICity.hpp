#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/ICity.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class ICity : public GameCore::Cache::Lua::ICity {
public:
    // XP2 declaration 0x280d800
    static void Register(lua_State * L);
    // XP2 declaration 0x280d870
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280d940
    static int32 lGetCulturalIdentity(lua_State * L);
    // XP2 declaration 0x280d970
    static int32 lGetLoyaltyAdvice(lua_State * L);
    // XP2 declaration 0x280d9e0
    static int32 lGetAssignedGovernor(lua_State * L);
    // XP2 declaration 0x280da60
    static int32 lGetAllAssignedGovernors(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
