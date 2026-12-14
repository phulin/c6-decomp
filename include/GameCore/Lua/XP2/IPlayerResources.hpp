#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/IPlayerResources.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerResources : public GameCore::Lua::IPlayerResources {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cebaa0
    static int32_t lChangeResourceAmount(lua_State * L);
public:
    IPlayerResources();
};

} // namespace GameCore::Lua::XP2
