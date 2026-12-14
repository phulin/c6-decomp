#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion> {
public:
    // Linux XP2 RVA 0x2cb55f0
    static const char* GetTypeName() { return "GameReligion"; }
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cbecf0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
protected:
    static int32_t lGetReligions(lua_State * L);
    static int32_t lFoundPantheonHash(lua_State * L);
    static int32_t lAddBeliefHash(lua_State * L);
public:
    IGameReligion();
protected:
    static int32_t lHasBeenFounded(lua_State * L);
    static int32_t lHasBeliefEachType(lua_State * L);
    static int32_t lIsInSomePantheon(lua_State * L);
    static int32_t lIsInSomeReligion(lua_State * L);
    static int32_t lIsNewTypeForReligion(lua_State * L);
    static int32_t lIsTooManyForReligion(lua_State * L);
    static int32_t lFoundPantheon(lua_State * L);
    static int32_t lFoundReligion(lua_State * L);
    static int32_t lAddBelief(lua_State * L);
    static int32_t lAddBuilding(lua_State * L);
};

} // namespace GameCore::Lua
