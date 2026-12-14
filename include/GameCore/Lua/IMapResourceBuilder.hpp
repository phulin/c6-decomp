#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapResourceBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder> {
public:
    // XP2 declaration 0x2ccabb0
    // DWARF: static GameCore::Map::Resource::Builder * GetInstance(lua_State *, int);
    static GameCore::Map::Resource::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccabc0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(lua_State * L);
    // Linux XP2 RVA 0x2ce91e0
    static const char* GetInstanceName() { return "ResourceBuilder"; }
};

} // namespace GameCore::Lua
