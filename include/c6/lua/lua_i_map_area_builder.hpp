#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IMapAreaBuilder
namespace GameCore::Lua {
class IMapAreaBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder> {
public:
    // XP2 declaration 0x2ce9360
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc5540
    static GameCore::Map::Area::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc5550
    static void RegisterMembers(lua_State * L);
};
}
#endif // XP2 scaffold
