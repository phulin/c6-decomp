#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Lua/IGovernor.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IGovernor : public GameCore::Cache::Lua::IGovernor {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
    IGovernor();
protected:
    // XP2 declaration 0x2813040
    static int32_t lCanAssignToMajorCiv(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
