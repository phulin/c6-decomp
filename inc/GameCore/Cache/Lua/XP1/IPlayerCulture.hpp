#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IPlayerCulture.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerCulture : public GameCore::Cache::Lua::IPlayerCulture {
public:
    // XP2 declaration 0x280f170
    static void Register(lua_State * L);
    // XP2 declaration 0x280f1e0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f240
    static int32 lGetPolicyToUnlock(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
