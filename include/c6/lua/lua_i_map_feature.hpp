#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IMapFeature
namespace GameCore::Lua {
class IMapFeature : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance> {
public:
    // XP2 declaration 0x2cc5c80
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cc5ec0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cc5fc0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cc5d10
    static int32 lGetType(lua_State * L);
    // XP2 declaration 0x2cc5d60
    static int32 lGetDirection(lua_State * L);
    // XP2 declaration 0x2cc5db0
    static int32 lGetPlots(lua_State * L);
};
}
#endif // XP2 scaffold
