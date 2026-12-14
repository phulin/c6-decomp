#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerGreatPeoplePoints : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints">> {
public:
    // XP2 declaration 0x279e9a0
    static const char * GetTypeName();
    // XP2 declaration 0x27a4bc0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4c30
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4c40
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x27a4cb0
    IPlayerGreatPeoplePoints();
protected:
    // XP2 declaration 0x27a4cd0
    // DWARF: static int32 lGetPointsTotal(lua_State * L);
    static int32_t lGetPointsTotal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a4ce0
    // DWARF: static int32 lGetPointsPerTurn(lua_State * L);
    static int32_t lGetPointsPerTurn(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
