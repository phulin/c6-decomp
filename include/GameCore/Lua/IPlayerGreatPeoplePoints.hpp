#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerGreatPeoplePoints : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cda190
    static int32_t lSetPointsTotal(lua_State * L);
    // XP2 declaration 0x2cda220
    static int32_t lChangePointsTotal(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
protected:
    // XP2 declaration 0x2cda290
    static int32_t lGetPointsTotal(lua_State * L);
    // XP2 declaration 0x2cda2a0
    static int32_t lCalculatePointsPerTurn(lua_State * L);
};

} // namespace GameCore::Lua
