#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IPlayerGreatPeoplePoints.hpp"

namespace xp2::GameCore::Cache::Lua::XP1 {

class IPlayerGreatPeoplePoints : public GameCore::Cache::Lua::IPlayerGreatPeoplePoints {
public:
    // XP2 declaration 0x280f580
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f5f0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x280f630
    IPlayerGreatPeoplePoints();
protected:
    // XP2 declaration 0x280f650
    // DWARF: static int32 lIsNoPatronageWith(lua_State * L);
    static int32_t lIsNoPatronageWith(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua::XP1
