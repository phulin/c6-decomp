#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ICity.hpp"

namespace GameCore::Lua::XP1 {

class ICity : public GameCore::Lua::ICity {
public:
    // XP2 declaration 0x2ce9f60
    static void Register(lua_State * L);
    // XP2 declaration 0x2ce9fd0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cea010
    static int32_t lChangeLoyalty(lua_State * L);
public:
    // XP2 declaration 0x2cea070
    ICity();
};

} // namespace GameCore::Lua::XP1
