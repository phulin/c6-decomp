#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/ICityCulturalIdentity.hpp"

namespace GameCore::Cache::Lua::XP2 {

class ICityCulturalIdentity : public GameCore::Cache::Lua::ICityCulturalIdentity {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280ff20
    static int32_t lGetIdentitySourcesBreakdown(lua_State * L);
    // XP2 declaration 0x2810830
    static int32_t lGetIdentitySourcesDetailedBreakdown(lua_State * L);
public:
    ICityCulturalIdentity();
};

} // namespace GameCore::Cache::Lua::XP2
