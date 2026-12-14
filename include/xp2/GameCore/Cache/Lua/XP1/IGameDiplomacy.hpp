#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IGameDiplomacy.hpp"

namespace xp2::GameCore::Cache::Lua::XP1 {

class IGameDiplomacy : public GameCore::Cache::Lua::IGameDiplomacy {
public:
    // XP2 declaration 0x280e7d0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280e840
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x280e880
    // DWARF: static int32 lGetAllianceBenefitsString(lua_State * L);
    static int32_t lGetAllianceBenefitsString(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x280e950
    IGameDiplomacy();
};

} // namespace xp2::GameCore::Cache::Lua::XP1
