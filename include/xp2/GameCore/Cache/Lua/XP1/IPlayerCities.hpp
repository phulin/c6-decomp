#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IPlayerCities.hpp"

namespace xp2::GameCore::Cache::Lua::XP1 {

class IPlayerCities : public GameCore::Cache::Lua::IPlayerCities {
public:
    // XP2 declaration 0x280f070
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280f0e0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x280f120
    // DWARF: static int32 lGetNextRebelledCity(lua_State * L);
    static int32_t lGetNextRebelledCity(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x280f150
    IPlayerCities();
};

} // namespace xp2::GameCore::Cache::Lua::XP1
