#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP1::ICityManager
namespace GameCore::Lua::XP1 {
class ICityManager : public GameCore::Lua::ICityManager {
public:
    // XP2 declaration 0x2cea190
    ICityManager();
    // XP2 declaration 0x2cea090
    static void Register(lua_State * L);
    // XP2 declaration 0x2cea100
    virtual void RegisterMembers(lua_State * L);  // virtual slot 0
protected:
    // XP2 declaration 0x2cea120
    static int32 lGetFreeCityAt(lua_State * L);
};
}
#endif // XP2 scaffold
