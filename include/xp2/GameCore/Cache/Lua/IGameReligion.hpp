#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameReligion : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion">> {
public:
    // XP2 declaration 0x278b250
    static const char * GetTypeName();
    // XP2 declaration 0x27960e0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2796150
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2796160
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2796300
    // DWARF: static int32 lGetReligions(lua_State * L);
    static int32_t lGetReligions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27964d0
    // DWARF: static int32 lGetName(lua_State * L);
    static int32_t lGetName(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2796570
    IGameReligion();
protected:
    // XP2 declaration 0x2796590
    // DWARF: static int32 lHasBeenFounded(lua_State * L);
    static int32_t lHasBeenFounded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27965a0
    // DWARF: static int32 lHasBeliefEachType(lua_State * L);
    static int32_t lHasBeliefEachType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27965b0
    // DWARF: static int32 lIsInSomePantheon(lua_State * L);
    static int32_t lIsInSomePantheon(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27965c0
    // DWARF: static int32 lIsInSomeReligion(lua_State * L);
    static int32_t lIsInSomeReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27965d0
    // DWARF: static int32 lIsNewTypeForReligion(lua_State * L);
    static int32_t lIsNewTypeForReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27965e0
    // DWARF: static int32 lIsTooManyForReligion(lua_State * L);
    static int32_t lIsTooManyForReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27965f0
    // DWARF: static int32 lGetMinimumFaithNextPantheon(lua_State * L);
    static int32_t lGetMinimumFaithNextPantheon(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
