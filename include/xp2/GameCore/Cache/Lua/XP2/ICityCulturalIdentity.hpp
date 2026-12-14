#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/ICityCulturalIdentity.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class ICityCulturalIdentity : public GameCore::Cache::Lua::ICityCulturalIdentity {
public:
    // XP2 declaration 0x280fc00
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280fc70
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x280ff20
    // DWARF: static int32 lGetIdentitySourcesBreakdown(lua_State * L);
    static int32_t lGetIdentitySourcesBreakdown(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2810830
    // DWARF: static int32 lGetIdentitySourcesDetailedBreakdown(lua_State * L);
    static int32_t lGetIdentitySourcesDetailedBreakdown(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x28121c0
    ICityCulturalIdentity();
};

} // namespace xp2::GameCore::Cache::Lua::XP2
