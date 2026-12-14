#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapResourceBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder> {
public:
    // XP2 declaration 0x2ccabb0
    // DWARF: static GameCore::Map::Resource::Builder * GetInstance(lua_State *, int);
    static GameCore::Map::Resource::Builder * GetInstance(lua_State *, int);
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(lua_State * L);
    // Linux XP2 RVA 0x2ce91e0
    static const char* GetInstanceName() { return "ResourceBuilder"; }
protected:
    static int32_t lSetResourceType(lua_State* L);
    static int32_t lSetResourceCount(lua_State* L);
    static int32_t lGetAdjacentResourceCount(lua_State* L);
    static int32_t lChangeResourceCount(lua_State* L);
    static int32_t lCanHaveResource(lua_State* L);
};

} // namespace GameCore::Lua
