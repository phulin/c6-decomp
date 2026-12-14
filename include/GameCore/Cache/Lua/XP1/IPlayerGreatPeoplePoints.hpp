#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayerGreatPeoplePoints.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerGreatPeoplePoints : public GameCore::Cache::Lua::IPlayerGreatPeoplePoints {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
    IPlayerGreatPeoplePoints();
protected:
    // XP2 declaration 0x280f650
    static int32_t lIsNoPatronageWith(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
