#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::ICityManager
namespace GameCore::Lua {
class ICityManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager> {
public:
    // XP2 declaration 0x2ca5e40
    ICityManager();
    // XP2 declaration 0x2ca57e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ca5f50
    static const char * GetInstanceName();
    // XP2 declaration 0x2ca5850
    static GameCore::City::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ca5860
    virtual void RegisterMembers(lua_State * L);  // virtual slot 0
protected:
    // XP2 declaration 0x2ca5950
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x2ca5a00
    static int32 lGetCityAt(lua_State * L);
    // XP2 declaration 0x2ca5a60
    static int32 lDestroyCity(lua_State * L);
    // XP2 declaration 0x2ca5b30
    static int32 lTransferCity(lua_State * L);
    // XP2 declaration 0x2ca5ba0
    static int32 lTransferCityToFreeCities(lua_State * L);
    // XP2 declaration 0x2ca5c00
    static int32 lSetAsCapital(lua_State * L);
    // XP2 declaration 0x2ca5c30
    static int32 lSetAsOriginalCapital(lua_State * L);
    // No separate body
    static int32 lGetFreeCityAt(lua_State *);
    // XP2 declaration 0x2ca5c60
    static int32 lGetDistrict(lua_State * L);
    // XP2 declaration 0x2ca5d10
    static int32 lGetDistrictAt(lua_State * L);
    // XP2 declaration 0x2ca5d70
    static int32 lDestroyDistrict(lua_State * L);
};
}
#endif // XP2 scaffold
