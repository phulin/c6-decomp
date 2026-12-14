#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayerResources.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerResources : public GameCore::Lua::IPlayerResources {
public:
    // XP2 declaration 0x2ceb9f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceba60
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cebaa0
    static int32_t lChangeResourceAmount(lua_State * L);
public:
    // XP2 declaration 0x2cebaf0
    IPlayerResources();
};

} // namespace GameCore::Lua::XP2
