#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IGovernor.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IGovernor : public GameCore::Cache::Lua::IGovernor {
public:
    // XP2 declaration 0x2812f70
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2812fe0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2813020
    IGovernor();
protected:
    // XP2 declaration 0x2813040
    // DWARF: static int32 lCanAssignToMajorCiv(lua_State * L);
    static int32_t lCanAssignToMajorCiv(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua::XP2
