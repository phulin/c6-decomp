#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IMap.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IMap : public GameCore::Cache::Lua::IMap {
public:
    static void Register(lua_State * L);
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x280ea00
    static int32_t lGetContinentPlotsLoyalty(lua_State * L);
public:
    IMap();
};

} // namespace GameCore::Cache::Lua::XP1
