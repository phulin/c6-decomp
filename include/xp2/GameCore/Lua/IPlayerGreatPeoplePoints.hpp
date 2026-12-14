#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerGreatPeoplePoints : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints">> {
public:
    // XP2 declaration 0x2cd62b0
    static const char * GetTypeName();
    // XP2 declaration 0x2cda0d0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cda190
    // DWARF: static int32 lSetPointsTotal(lua_State * L);
    static int32_t lSetPointsTotal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda220
    // DWARF: static int32 lChangePointsTotal(lua_State * L);
    static int32_t lChangePointsTotal(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cda280
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cda290
    // DWARF: static int32 lGetPointsTotal(lua_State * L);
    static int32_t lGetPointsTotal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cda2a0
    // DWARF: static int32 lCalculatePointsPerTurn(lua_State * L);
    static int32_t lCalculatePointsPerTurn(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
