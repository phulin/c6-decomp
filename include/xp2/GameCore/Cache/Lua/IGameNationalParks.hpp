#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameNationalParks : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks">> {
public:
    // XP2 declaration 0x278b240
    static const char * GetTypeName();
    // XP2 declaration 0x2795470
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27954e0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27954f0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2795640
    // DWARF: static int32 lIsNationalPark(lua_State * L);
    static int32_t lIsNationalPark(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27956d0
    // DWARF: static int32 lGetNationalParkName(lua_State * L);
    static int32_t lGetNationalParkName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27957a0
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27957d0
    // DWARF: static int32 lGetAtIndex(lua_State * L);
    static int32_t lGetAtIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2795830
    // DWARF: static int32 lGetAtLocation(lua_State * L);
    static int32_t lGetAtLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27958c0
    // DWARF: static int32 lGetPossibleParkTiles(lua_State * L);
    static int32_t lGetPossibleParkTiles(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2795ae0
    // DWARF: static int32 lEnumerateNationalParks(lua_State * L);
    static int32_t lEnumerateNationalParks(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2795f30
    IGameNationalParks();
};

} // namespace xp2::GameCore::Cache::Lua
