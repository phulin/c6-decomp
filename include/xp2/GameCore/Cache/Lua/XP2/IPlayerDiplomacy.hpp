#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/XP1/IPlayerDiplomacy.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IPlayerDiplomacy : public GameCore::Cache::Lua::XP1::IPlayerDiplomacy {
public:
    // XP2 declaration 0x2813890
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813900
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2813970
    // DWARF: static int32 lGetGrievancesAgainst(lua_State * L);
    static int32_t lGetGrievancesAgainst(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x28139c0
    IPlayerDiplomacy();
protected:
    // XP2 declaration 0x28139e0
    // DWARF: static int32 lCalcFavorPerTurnFromAlliances(lua_State * L);
    static int32_t lCalcFavorPerTurnFromAlliances(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua::XP2
