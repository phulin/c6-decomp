#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IWorldBuilderConfigurationManager : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager">> {
public:
    // XP2 declaration 0x2d403a0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2d40430
    // DWARF: static int32 lGetMapValues(lua_State * L);
    static int32_t lGetMapValues(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40720
    // DWARF: static int32 lGetMapValue(lua_State * L);
    static int32_t lGetMapValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d407e0
    // DWARF: static int32 lSetMapValue(lua_State * L);
    static int32_t lSetMapValue(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d408d0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d40a60
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
