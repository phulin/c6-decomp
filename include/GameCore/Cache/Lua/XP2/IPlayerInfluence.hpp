#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayerInfluence.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerInfluence : public GameCore::Cache::Lua::IPlayerInfluence {
public:
    // XP2 declaration 0x28139f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2813a60
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2813aa0
    IPlayerInfluence();
protected:
    // XP2 declaration 0x2813ac0
    static int32_t lIsSuzerainUniqueBonusDisabled(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
