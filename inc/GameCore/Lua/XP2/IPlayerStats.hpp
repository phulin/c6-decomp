#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/IPlayerStats.hpp"
#include "int32.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerStats : public GameCore::Lua::IPlayerStats {
public:
    // XP2 declaration 0x2cebb10
    static void Register(lua_State * L);
    // XP2 declaration 0x2cebb80
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cebbe0
    static int32 lChangeScienceVictoryPoints(lua_State * L);
};

} // namespace GameCore::Lua::XP2
