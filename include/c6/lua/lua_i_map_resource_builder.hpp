#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IMapResourceBuilder
namespace GameCore::Lua {
class IMapResourceBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder> {
public:
    // XP2 declaration 0x2ce91e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccabb0
    static GameCore::Map::Resource::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccabc0
    static void RegisterMembers(lua_State * L);
};
}
#endif // XP2 scaffold
