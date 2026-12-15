#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IWorldBuilderConfigurationManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2d40430
    static int32_t lGetMapValues(lua_State * L);
    // XP2 declaration 0x2d40720
    static int32_t lGetMapValue(lua_State * L);
    // XP2 declaration 0x2d407e0
    static int32_t lSetMapValue(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
