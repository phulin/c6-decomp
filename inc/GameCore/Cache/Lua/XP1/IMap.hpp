#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IMap.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IMap : public GameCore::Cache::Lua::IMap {
public:
    // XP2 declaration 0x280e970
    static void Register(lua_State * L);
    // XP2 declaration 0x280e9e0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x280ea00
    static int32 lGetContinentPlotsLoyalty(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
