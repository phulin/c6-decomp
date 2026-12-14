#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IPlayerInfluence.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IPlayerInfluence : public GameCore::Cache::Lua::IPlayerInfluence {
public:
    // XP2 declaration 0x28139f0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2813a60
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2813aa0
    IPlayerInfluence();
protected:
    // XP2 declaration 0x2813ac0
    // DWARF: static int32 lIsSuzerainUniqueBonusDisabled(lua_State * L);
    static int32_t lIsSuzerainUniqueBonusDisabled(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua::XP2
