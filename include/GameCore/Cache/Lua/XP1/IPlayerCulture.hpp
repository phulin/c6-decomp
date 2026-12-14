#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayerCulture.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerCulture : public GameCore::Cache::Lua::IPlayerCulture {
public:
    // XP2 declaration 0x280f170
    static void Register(lua_State * L);
    // XP2 declaration 0x280f1e0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x280f220
    IPlayerCulture();
protected:
    // XP2 declaration 0x280f240
    static int32_t lGetPolicyToUnlock(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
