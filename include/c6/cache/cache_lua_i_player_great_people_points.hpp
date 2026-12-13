#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerGreatPeoplePoints
namespace GameCore::Cache::Lua {
class IPlayerGreatPeoplePoints : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints> {
public:
    // XP2 declaration 0x27a4cb0
    IPlayerGreatPeoplePoints();
    // XP2 declaration 0x27a4bc0
    static void Register(lua_State * L);
    // XP2 declaration 0x27a4c40
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x27a4c30
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e9a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a4cd0
    static int32 lGetPointsTotal(lua_State * L);
    // XP2 declaration 0x27a4ce0
    static int32 lGetPointsPerTurn(lua_State * L);
};
}
#endif // XP2 scaffold
