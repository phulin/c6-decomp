#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IWorldBuilderConfigurationManager
namespace GameCore::Lua {
class IWorldBuilderConfigurationManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager> {
public:
    // XP2 declaration 0x2d403a0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2d408d0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2d40a60
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2d40430
    static int32 lGetMapValues(lua_State * L);
    // XP2 declaration 0x2d40720
    static int32 lGetMapValue(lua_State * L);
    // XP2 declaration 0x2d407e0
    static int32 lSetMapValue(lua_State * L);
};
}
#endif // XP2 scaffold
