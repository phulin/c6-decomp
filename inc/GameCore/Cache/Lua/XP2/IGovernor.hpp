#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IGovernor.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGovernor : public GameCore::Cache::Lua::IGovernor {
public:
    // XP2 declaration 0x2812f70
    static void Register(lua_State * L);
    // XP2 declaration 0x2812fe0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2813040
    static int32 lCanAssignToMajorCiv(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
