#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapConfiguration : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance">> {
public:
    // XP2 declaration 0x2cc5b40
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc5b50
    // DWARF: static const GameCore::Configuration::Map::Instance * GetInstance(lua_State *, int);
    static const GameCore::Configuration::Map::Instance * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cc5b70
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cc5b90
    // DWARF: static int32 lGetValue(lua_State * L);
    static int32_t lGetValue(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
