#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IPlayer.hpp"

namespace xp2::GameCore::Cache::Lua::XP1 {

class IPlayer : public GameCore::Cache::Lua::IPlayer {
public:
    // XP2 declaration 0x280ec10
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280ec80
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x280ed20
    // DWARF: static int32 lIsFreeCities(lua_State * L);
    static int32_t lIsFreeCities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280ed50
    // DWARF: static int32 lGetCivilianLoyalty(lua_State * L);
    static int32_t lGetCivilianLoyalty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280eda0
    // DWARF: static int32 lGetGovernors(lua_State * L);
    static int32_t lGetGovernors(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x280edd0
    IPlayer();
};

} // namespace xp2::GameCore::Cache::Lua::XP1
