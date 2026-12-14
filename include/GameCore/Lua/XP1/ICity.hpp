#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ICity.hpp"

namespace GameCore::Lua::XP1 {

class ICity : public GameCore::Lua::ICity {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cea010
    static int32_t lChangeLoyalty(lua_State * L);
public:
    ICity();
};

} // namespace GameCore::Lua::XP1
