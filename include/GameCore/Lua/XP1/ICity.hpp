#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ICity.hpp"

namespace GameCore::Lua::XP1 {

class ICity : public GameCore::Lua::ICity {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    static int32_t lChangeLoyalty(lua_State * L);
public:
    ICity();
};

} // namespace GameCore::Lua::XP1
