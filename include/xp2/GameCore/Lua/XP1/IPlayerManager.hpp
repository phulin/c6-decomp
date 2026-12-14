#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IPlayerManager.hpp"

namespace xp2::GameCore::Lua::XP1 {

class IPlayerManager : public GameCore::Lua::IPlayerManager {
public:
    // XP2 declaration 0x2ceac20
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceac90
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ceacd0
    // DWARF: static int32 lGetFreeCitiesPlayer(lua_State * L);
    static int32_t lGetFreeCitiesPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cead00
    // DWARF: static int32 lGetFreeCitiesPlayerID(lua_State * L);
    static int32_t lGetFreeCitiesPlayerID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cead30
    IPlayerManager();
};

} // namespace xp2::GameCore::Lua::XP1
