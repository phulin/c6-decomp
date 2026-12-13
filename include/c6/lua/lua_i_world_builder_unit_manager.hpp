#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IWorldBuilderUnitManager
namespace GameCore::Lua {
class IWorldBuilderUnitManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager> {
public:
    // XP2 declaration 0x2d47db0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2d48140
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2d42210
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2d47e70
    static int32 lCreate(lua_State * L);
    // XP2 declaration 0x2d47f60
    static int32 lRemove(lua_State * L);
    // XP2 declaration 0x2d47fd0
    static int32 lRemoveAt(lua_State * L);
    // XP2 declaration 0x2d480f0
    static int32 lRemoveAll(lua_State * L);
};
}
#endif // XP2 scaffold
