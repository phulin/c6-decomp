#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapResourceBuilder : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder">> {
public:
    // XP2 declaration 0x2ccabb0
    // DWARF: static GameCore::Map::Resource::Builder * GetInstance(lua_State *, int);
    static GameCore::Map::Resource::Builder * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ccabc0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce91e0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
