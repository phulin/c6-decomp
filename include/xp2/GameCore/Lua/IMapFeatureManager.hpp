#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapFeatureManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager">> {
public:
    // XP2 declaration 0x2cc5fd0
    // DWARF: static GameCore::Map::Feature::Manager * GetInstance(lua_State *, int);
    static GameCore::Map::Feature::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cc5fe0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cc6170
    // DWARF: static int32 lIsVolcano(lua_State * L);
    static int32_t lIsVolcano(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc61d0
    // DWARF: static int32 lGetNumVolcanoes(lua_State * L);
    static int32_t lGetNumVolcanoes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6200
    // DWARF: static int32 lGetNumNaturalWonderVolcanoes(lua_State * L);
    static int32_t lGetNumNaturalWonderVolcanoes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6230
    // DWARF: static int32 lGetNumActiveVolcanoes(lua_State * L);
    static int32_t lGetNumActiveVolcanoes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6260
    // DWARF: static int32 lGetVolcanoTypeAtIndex(lua_State * L);
    static int32_t lGetVolcanoTypeAtIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc62a0
    // DWARF: static int32 lGetVolcanoType(lua_State * L);
    static int32_t lGetVolcanoType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc62f0
    // DWARF: static int32 lGetVolcanoName(lua_State * L);
    static int32_t lGetVolcanoName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6380
    // DWARF: static int32 lGetVolcanoNameByType(lua_State * L);
    static int32_t lGetVolcanoNameByType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6410
    // DWARF: static int32 lGetPercentVolcanoesActive(lua_State * L);
    static int32_t lGetPercentVolcanoesActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6440
    // DWARF: static int32 lGetNumEruptions(lua_State * L);
    static int32_t lGetNumEruptions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6470
    // DWARF: static int32 lGetTotalVolcanoes(lua_State * L);
    static int32_t lGetTotalVolcanoes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc64a0
    // DWARF: static int32 lGetNumNormalVolcanoes(lua_State * L);
    static int32_t lGetNumNormalVolcanoes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc64e0
    // DWARF: static int32 lGetNamedVolcanoes(lua_State * L);
    static int32_t lGetNamedVolcanoes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6790
    // DWARF: static int32 lCanSufferEruption(lua_State * L);
    static int32_t lCanSufferEruption(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc67f0
    // DWARF: static int32 lIsActiveVolcano(lua_State * L);
    static int32_t lIsActiveVolcano(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6850
    // DWARF: static int32 lIsVolcanoErupting(lua_State * L);
    static int32_t lIsVolcanoErupting(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc68e0
    // DWARF: static int32 lIsAffectedByEruption(lua_State * L);
    static int32_t lIsAffectedByEruption(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9cd0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
