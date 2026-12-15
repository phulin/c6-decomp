#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnitTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27b49f0
    static int32_t lGetLastOriginTradeCityComponentID(lua_State * L);
    // XP2 declaration 0x27b4a30
    static int32_t lGetLastDestinationTradeCityComponentID(lua_State * L);
public:
    IUnitTrade();
};

} // namespace GameCore::Cache::Lua
