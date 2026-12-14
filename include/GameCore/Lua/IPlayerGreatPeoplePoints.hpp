#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerGreatPeoplePoints : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints> {
public:
    // Linux XP2 RVA 0x2cd62b0
    static const char* GetTypeName() { return "PlayerGreatPeoplePoints"; }
    // XP2 declaration 0x2cda0d0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cda190
    static int32_t lSetPointsTotal(lua_State * L);
    // XP2 declaration 0x2cda220
    static int32_t lChangePointsTotal(lua_State * L);
public:
    // Linux XP2 RVA 0x2cda280
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cda290
    static int32_t lGetPointsTotal(lua_State * L);
    // XP2 declaration 0x2cda2a0
    static int32_t lCalculatePointsPerTurn(lua_State * L);
};

} // namespace GameCore::Lua
