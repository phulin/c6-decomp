#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IGameDiplomacy.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IGameDiplomacy : public GameCore::Cache::Lua::IGameDiplomacy {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280e880
    static int32_t lGetAllianceBenefitsString(lua_State * L);
public:
    IGameDiplomacy();
};

} // namespace GameCore::Cache::Lua::XP1
