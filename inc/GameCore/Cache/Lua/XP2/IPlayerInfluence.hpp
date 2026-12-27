#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IPlayerInfluence.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerInfluence : public GameCore::Cache::Lua::IPlayerInfluence {
public:
    // XP2 declaration 0x28139f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2813a60
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2813ac0
    static int32 lIsSuzerainUniqueBonusDisabled(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
