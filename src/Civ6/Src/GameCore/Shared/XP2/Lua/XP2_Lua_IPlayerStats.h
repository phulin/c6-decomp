#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerStats.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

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

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
namespace GameCore::Lua::XP2 {
inline int32 IPlayerStats::lChangeScienceVictoryPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Stats::ChangeScienceVictoryPoints);
}
}
