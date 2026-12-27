#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IPlayerGreatPeoplePoints.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerGreatPeoplePoints : public GameCore::Cache::Lua::IPlayerGreatPeoplePoints {
public:
    // XP2 declaration 0x280f580
    static void Register(lua_State * L);
    // XP2 declaration 0x280f5f0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f650
    static int32 lIsNoPatronageWith(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
