#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion> {
public:
    // Linux XP2 RVA 0x278b250
    static const char* GetTypeName() { return "CacheGameReligion"; }
    // XP2 declaration 0x27960e0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2796150
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2796160
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2796300
    static int32_t lGetReligions(lua_State * L);
    // XP2 declaration 0x27964d0
    static int32_t lGetName(lua_State * L);
public:
    // XP2 declaration 0x2796570
    IGameReligion();
protected:
    // XP2 declaration 0x2796590
    static int32_t lHasBeenFounded(lua_State * L);
    // XP2 declaration 0x27965a0
    static int32_t lHasBeliefEachType(lua_State * L);
    // XP2 declaration 0x27965b0
    static int32_t lIsInSomePantheon(lua_State * L);
    // XP2 declaration 0x27965c0
    static int32_t lIsInSomeReligion(lua_State * L);
    // XP2 declaration 0x27965d0
    static int32_t lIsNewTypeForReligion(lua_State * L);
    // XP2 declaration 0x27965e0
    static int32_t lIsTooManyForReligion(lua_State * L);
    // XP2 declaration 0x27965f0
    static int32_t lGetMinimumFaithNextPantheon(lua_State * L);
};

} // namespace GameCore::Cache::Lua
