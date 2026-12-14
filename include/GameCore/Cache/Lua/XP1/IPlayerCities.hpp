#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IPlayerCities.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerCities : public GameCore::Cache::Lua::IPlayerCities {
public:
    static void Register(lua_State * L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f120
    static int32_t lGetNextRebelledCity(lua_State * L);
public:
    IPlayerCities();
};

} // namespace GameCore::Cache::Lua::XP1
