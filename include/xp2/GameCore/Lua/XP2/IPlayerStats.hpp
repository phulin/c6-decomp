#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IPlayerStats.hpp"

namespace xp2::GameCore::Lua::XP2 {

class IPlayerStats : public GameCore::Lua::IPlayerStats {
public:
    // XP2 declaration 0x2cebb10
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cebb80
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2cebbc0
    IPlayerStats();
protected:
    // XP2 declaration 0x2cebbe0
    // DWARF: static int32 lChangeScienceVictoryPoints(lua_State * L);
    static int32_t lChangeScienceVictoryPoints(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua::XP2
