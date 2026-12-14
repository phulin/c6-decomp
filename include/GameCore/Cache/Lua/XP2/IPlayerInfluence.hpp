#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Lua/IPlayerInfluence.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerInfluence : public GameCore::Cache::Lua::IPlayerInfluence {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
    IPlayerInfluence();
protected:
    // XP2 declaration 0x2813ac0
    static int32_t lIsSuzerainUniqueBonusDisabled(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
