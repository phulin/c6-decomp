#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints
namespace GameCore::Cache::Lua::XP1 {
class IPlayerGreatPeoplePoints : public GameCore::Cache::Lua::IPlayerGreatPeoplePoints {
public:
    // XP2 declaration 0x280f630
    IPlayerGreatPeoplePoints();
    // XP2 declaration 0x280f580
    static void Register(lua_State * L);
    // XP2 declaration 0x280f5f0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x280f650
    static int32 lIsNoPatronageWith(lua_State * L);
};
}
#endif // XP2 scaffold
