#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameSummary : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance">> {
public:
    // XP2 declaration 0x2cbf6c0
    static GameCore::GameSummary::Instance * EditInstance();
    // XP2 declaration 0x2cbf6e0
    static const GameCore::GameSummary::Instance * GetInstance();
    // XP2 declaration 0x2cbf700
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cbf7d0
    // DWARF: static int32 lGetDataSetCount(lua_State * L);
    static int32_t lGetDataSetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf810
    // DWARF: static int32 lGetDataSetName(lua_State * L);
    static int32_t lGetDataSetName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf890
    // DWARF: static int32 lGetDataSetDisplayName(lua_State * L);
    static int32_t lGetDataSetDisplayName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf910
    // DWARF: static int32 lGetDataSetDisplayDescription(lua_State * L);
    static int32_t lGetDataSetDisplayDescription(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf990
    // DWARF: static int32 lGetDataSetVisible(lua_State * L);
    static int32_t lGetDataSetVisible(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbf9e0
    // DWARF: static int32 lCoalesceDataSet(lua_State * L);
    static int32_t lCoalesceDataSet(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbfbb0
    // DWARF: static int32 lGetDataSetValues(lua_State * L);
    static int32_t lGetDataSetValues(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbfd30
    // DWARF: static int32 lGetDataSetValue(lua_State * L);
    static int32_t lGetDataSetValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cbfe00
    // DWARF: static int32 lHasDataSetValues(lua_State * L);
    static int32_t lHasDataSetValues(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9560
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
