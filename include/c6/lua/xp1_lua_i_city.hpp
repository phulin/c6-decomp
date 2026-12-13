#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP1::ICity
namespace GameCore::Lua::XP1 {
class ICity : public GameCore::Lua::ICity {
public:
    // XP2 declaration 0x2cea070
    ICity();
    // XP2 declaration 0x2ce9f60
    static void Register(lua_State * L);
    // XP2 declaration 0x2ce9fd0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2cea010
    static int32 lChangeLoyalty(lua_State * L);
};
}
#endif // XP2 scaffold
