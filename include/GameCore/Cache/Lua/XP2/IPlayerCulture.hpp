#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayerCulture.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerCulture : public GameCore::Cache::Lua::XP1::IPlayerCulture {
public:
    // XP2 declaration 0x28134d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2813540
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2813660
    static int32_t lGetTurnsUntilDominant(lua_State * L);
    // XP2 declaration 0x28136b0
    static int32_t lGetTurnsUntilVictory(lua_State * L);
    // XP2 declaration 0x28136e0
    static int32_t lCanPolicyBeSlotted(lua_State * L);
    // XP2 declaration 0x2813740
    static int32_t lIsPolicyBanned(lua_State * L);
    // XP2 declaration 0x28137a0
    static int32_t lIsAutoThemedEligible(lua_State * L);
public:
    // XP2 declaration 0x28137f0
    IPlayerCulture();
protected:
    // XP2 declaration 0x2813810
    static int32_t lIsEverAutoThemable(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
