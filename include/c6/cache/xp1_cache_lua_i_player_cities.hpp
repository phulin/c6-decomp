#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IPlayerCities
namespace GameCore::Cache::Lua::XP1 {
class IPlayerCities : public GameCore::Cache::Lua::IPlayerCities {
public:
    // XP2 declaration 0x280f150
    IPlayerCities();
    // XP2 declaration 0x280f070
    static void Register(lua_State * L);
    // XP2 declaration 0x280f0e0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x280f120
    static int32 lGetNextRebelledCity(lua_State * L);
};
}
#endif // XP2 scaffold
