#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class Religion; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion> {
public:
    // XP2 declaration 0x27960e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2796160
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2796150
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b250
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2796300
    static int32 lGetReligions(lua_State * L);
    // XP2 declaration 0x2796590
    static int32 lHasBeenFounded(lua_State * L);
    // XP2 declaration 0x27965a0
    static int32 lHasBeliefEachType(lua_State * L);
    // XP2 declaration 0x27965b0
    static int32 lIsInSomePantheon(lua_State * L);
    // XP2 declaration 0x27965c0
    static int32 lIsInSomeReligion(lua_State * L);
    // XP2 declaration 0x27965d0
    static int32 lIsNewTypeForReligion(lua_State * L);
    // XP2 declaration 0x27965e0
    static int32 lIsTooManyForReligion(lua_State * L);
    // XP2 declaration 0x27965f0
    static int32 lGetMinimumFaithNextPantheon(lua_State * L);
    // XP2 declaration 0x27964d0
    static int32 lGetName(lua_State * L);
};

} // namespace GameCore::Cache::Lua
