#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameReligion : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">> {
public:
    // XP2 declaration 0x2cb55f0
    static const char * GetTypeName();
    // XP2 declaration 0x2cbec80
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbecf0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbed00
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cbef50
    // DWARF: static int32 lGetReligions(lua_State * L);
    static int32_t lGetReligions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf0e0
    // DWARF: static int32 lFoundPantheonHash(lua_State * L);
    static int32_t lFoundPantheonHash(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf150
    // DWARF: static int32 lAddBeliefHash(lua_State * L);
    static int32_t lAddBeliefHash(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cbf1c0
    IGameReligion();
protected:
    // XP2 declaration 0x2cbf1e0
    // DWARF: static int32 lHasBeenFounded(lua_State * L);
    static int32_t lHasBeenFounded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf1f0
    // DWARF: static int32 lHasBeliefEachType(lua_State * L);
    static int32_t lHasBeliefEachType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf200
    // DWARF: static int32 lIsInSomePantheon(lua_State * L);
    static int32_t lIsInSomePantheon(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf210
    // DWARF: static int32 lIsInSomeReligion(lua_State * L);
    static int32_t lIsInSomeReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf220
    // DWARF: static int32 lIsNewTypeForReligion(lua_State * L);
    static int32_t lIsNewTypeForReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf230
    // DWARF: static int32 lIsTooManyForReligion(lua_State * L);
    static int32_t lIsTooManyForReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf240
    // DWARF: static int32 lFoundPantheon(lua_State * L);
    static int32_t lFoundPantheon(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf250
    // DWARF: static int32 lFoundReligion(lua_State * L);
    static int32_t lFoundReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf260
    // DWARF: static int32 lAddBelief(lua_State * L);
    static int32_t lAddBelief(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf270
    // DWARF: static int32 lAddBuilding(lua_State * L);
    static int32_t lAddBuilding(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
