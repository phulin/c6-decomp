#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IGovernor.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGovernor : public GameCore::Cache::Lua::IGovernor {
public:
    // XP2 declaration 0x2812f70
    static void Register(lua_State * L);
    // XP2 declaration 0x2812fe0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2813020
    IGovernor();
protected:
    // XP2 declaration 0x2813040
    static int32_t lCanAssignToMajorCiv(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
