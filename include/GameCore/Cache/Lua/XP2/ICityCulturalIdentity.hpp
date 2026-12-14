#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/ICityCulturalIdentity.hpp"

namespace GameCore::Cache::Lua::XP2 {

class ICityCulturalIdentity : public GameCore::Cache::Lua::ICityCulturalIdentity {
public:
    // XP2 declaration 0x280fc00
    static void Register(lua_State * L);
    // XP2 declaration 0x280fc70
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280ff20
    static int32_t lGetIdentitySourcesBreakdown(lua_State * L);
    // XP2 declaration 0x2810830
    static int32_t lGetIdentitySourcesDetailedBreakdown(lua_State * L);
public:
    // XP2 declaration 0x28121c0
    ICityCulturalIdentity();
};

} // namespace GameCore::Cache::Lua::XP2
