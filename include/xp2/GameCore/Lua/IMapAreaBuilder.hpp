#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapAreaBuilder : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder">> {
public:
    // XP2 declaration 0x2cc5540
    // DWARF: static GameCore::Map::Area::Builder * GetInstance(lua_State *, int);
    static GameCore::Map::Area::Builder * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cc5550
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce9360
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
