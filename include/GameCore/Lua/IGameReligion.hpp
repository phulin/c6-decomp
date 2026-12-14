#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion> {
public:
    // Linux XP2 RVA 0x2cb55f0
    static const char* GetTypeName() { return "GameReligion"; }
    // XP2 declaration 0x2cbec80
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cbecf0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cbed00
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cbef50
    static int32_t lGetReligions(lua_State * L);
    // XP2 declaration 0x2cbf0e0
    static int32_t lFoundPantheonHash(lua_State * L);
    // XP2 declaration 0x2cbf150
    static int32_t lAddBeliefHash(lua_State * L);
public:
    // XP2 declaration 0x2cbf1c0
    IGameReligion();
protected:
    // XP2 declaration 0x2cbf1e0
    static int32_t lHasBeenFounded(lua_State * L);
    // XP2 declaration 0x2cbf1f0
    static int32_t lHasBeliefEachType(lua_State * L);
    // XP2 declaration 0x2cbf200
    static int32_t lIsInSomePantheon(lua_State * L);
    // XP2 declaration 0x2cbf210
    static int32_t lIsInSomeReligion(lua_State * L);
    // XP2 declaration 0x2cbf220
    static int32_t lIsNewTypeForReligion(lua_State * L);
    // XP2 declaration 0x2cbf230
    static int32_t lIsTooManyForReligion(lua_State * L);
    // XP2 declaration 0x2cbf240
    static int32_t lFoundPantheon(lua_State * L);
    // XP2 declaration 0x2cbf250
    static int32_t lFoundReligion(lua_State * L);
    // XP2 declaration 0x2cbf260
    static int32_t lAddBelief(lua_State * L);
    // XP2 declaration 0x2cbf270
    static int32_t lAddBuilding(lua_State * L);
};

} // namespace GameCore::Lua
