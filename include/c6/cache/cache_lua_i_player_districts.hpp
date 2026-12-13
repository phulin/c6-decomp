#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerDistricts
namespace GameCore::Cache::Lua {
class IPlayerDistricts : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts> {
public:
    // XP2 declaration 0x27a37a0
    IPlayerDistricts();
    // XP2 declaration 0x27a3520
    static void Register(lua_State * L);
    // XP2 declaration 0x27a35a0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x27a3590
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e990
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a36e0
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x27a3650
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x27a3710
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x27a3750
    static int32 lFindID(lua_State * L);
};
}
#endif // XP2 scaffold
