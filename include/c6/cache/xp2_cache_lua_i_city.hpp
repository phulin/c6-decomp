#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::ICity
namespace GameCore::Cache::Lua::XP2 {
class ICity : public GameCore::Cache::Lua::XP1::ICity {
public:
    // XP2 declaration 0x280f850
    ICity();
    // XP2 declaration 0x280f6d0
    static void Register(lua_State * L);
    // XP2 declaration 0x280f740
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x280f7b0
    static int32 lGetPower(lua_State * L);
    // XP2 declaration 0x280f7e0
    static int32 lGetPowerAdvice(lua_State * L);
};
}
#endif // XP2 scaffold
