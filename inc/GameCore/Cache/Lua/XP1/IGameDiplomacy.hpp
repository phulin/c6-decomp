#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IGameDiplomacy.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IGameDiplomacy : public GameCore::Cache::Lua::IGameDiplomacy {
public:
    // XP2 declaration 0x280e7d0
    static void Register(lua_State * L);
    // XP2 declaration 0x280e840
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280e880
    static int32 lGetAllianceBenefitsString(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
