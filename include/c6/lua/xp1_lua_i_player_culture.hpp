#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP1::IPlayerCulture
namespace GameCore::Lua::XP1 {
class IPlayerCulture : private GameCore::Lua::IPlayerCulture {
public:
    // XP2 declaration 0x2ceab80
    IPlayerCulture();
    // XP2 declaration 0x2ceaad0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceab40
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2ceaba0
    static int32 lGetPolicyToUnlock(lua_State * L);
};
}
#endif // XP2 scaffold
