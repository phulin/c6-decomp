#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class GreatPeoplePoints; }
struct lua_State;

#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IPlayerGreatPeoplePoints : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints> {
public:
    // XP2 declaration 0x2cda0d0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cda280
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd62b0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cda290
    static int32 lGetPointsTotal(lua_State * L);
    // XP2 declaration 0x2cda190
    static int32 lSetPointsTotal(lua_State * L);
    // XP2 declaration 0x2cda220
    static int32 lChangePointsTotal(lua_State * L);
    // XP2 declaration 0x2cda2a0
    static int32 lCalculatePointsPerTurn(lua_State * L);
};

} // namespace GameCore::Lua
