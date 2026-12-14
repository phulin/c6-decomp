#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IWorldBuilderConfigurationManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager> {
public:
    // XP2 declaration 0x2d403a0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2d40430
    static int32_t lGetMapValues(lua_State * L);
    // XP2 declaration 0x2d40720
    static int32_t lGetMapValue(lua_State * L);
    // XP2 declaration 0x2d407e0
    static int32_t lSetMapValue(lua_State * L);
public:
    // Linux XP2 RVA 0x2d408d0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x2d40a60
    static const char* GetTypeName() { return "WorldBuilderConfigurationManager"; }
};

} // namespace GameCore::Lua
