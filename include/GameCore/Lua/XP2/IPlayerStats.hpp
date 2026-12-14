#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/IPlayerStats.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerStats : public GameCore::Lua::IPlayerStats {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
    IPlayerStats();
protected:
    // XP2 declaration 0x2cebbe0
    static int32_t lChangeScienceVictoryPoints(lua_State * L);
};

} // namespace GameCore::Lua::XP2
