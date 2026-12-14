#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/XP1/IPlayerCulture.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IPlayerCulture : public GameCore::Cache::Lua::XP1::IPlayerCulture {
public:
    // XP2 declaration 0x28134d0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813540
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2813660
    // DWARF: static int32 lGetTurnsUntilDominant(lua_State * L);
    static int32_t lGetTurnsUntilDominant(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x28136b0
    // DWARF: static int32 lGetTurnsUntilVictory(lua_State * L);
    static int32_t lGetTurnsUntilVictory(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x28136e0
    // DWARF: static int32 lCanPolicyBeSlotted(lua_State * L);
    static int32_t lCanPolicyBeSlotted(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813740
    // DWARF: static int32 lIsPolicyBanned(lua_State * L);
    static int32_t lIsPolicyBanned(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x28137a0
    // DWARF: static int32 lIsAutoThemedEligible(lua_State * L);
    static int32_t lIsAutoThemedEligible(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x28137f0
    IPlayerCulture();
protected:
    // XP2 declaration 0x2813810
    // DWARF: static int32 lIsEverAutoThemable(lua_State * L);
    static int32_t lIsEverAutoThemable(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua::XP2
