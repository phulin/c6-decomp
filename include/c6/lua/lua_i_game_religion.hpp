#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IGameReligion
namespace GameCore::Lua {
class IGameReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion> {
public:
    // XP2 declaration 0x2cbf1c0
    IGameReligion();
    // XP2 declaration 0x2cbec80
    static void Register(lua_State * L);
    // XP2 declaration 0x2cbed00
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2cbecf0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb55f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cbef50
    static int32 lGetReligions(lua_State * L);
    // XP2 declaration 0x2cbf1e0
    static int32 lHasBeenFounded(lua_State * L);
    // XP2 declaration 0x2cbf1f0
    static int32 lHasBeliefEachType(lua_State * L);
    // XP2 declaration 0x2cbf200
    static int32 lIsInSomePantheon(lua_State * L);
    // XP2 declaration 0x2cbf210
    static int32 lIsInSomeReligion(lua_State * L);
    // XP2 declaration 0x2cbf220
    static int32 lIsNewTypeForReligion(lua_State * L);
    // XP2 declaration 0x2cbf230
    static int32 lIsTooManyForReligion(lua_State * L);
    // XP2 declaration 0x2cbf240
    static int32 lFoundPantheon(lua_State * L);
    // XP2 declaration 0x2cbf250
    static int32 lFoundReligion(lua_State * L);
    // XP2 declaration 0x2cbf260
    static int32 lAddBelief(lua_State * L);
    // XP2 declaration 0x2cbf270
    static int32 lAddBuilding(lua_State * L);
    // XP2 declaration 0x2cbf0e0
    static int32 lFoundPantheonHash(lua_State * L);
    // XP2 declaration 0x2cbf150
    static int32 lAddBeliefHash(lua_State * L);
};
}
#endif // XP2 scaffold
