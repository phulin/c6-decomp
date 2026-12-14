#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/IPlayerStats.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerStats : public GameCore::Lua::IPlayerStats {
public:
    // XP2 declaration 0x2cebb10
    static void Register(lua_State * L);
    // XP2 declaration 0x2cebb80
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cebbc0
    IPlayerStats();
protected:
    // XP2 declaration 0x2cebbe0
    static int32_t lChangeScienceVictoryPoints(lua_State * L);
};

} // namespace GameCore::Lua::XP2
