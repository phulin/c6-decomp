#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IGameSummary : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance> {
public:
    // XP2 declaration 0x2cbf6c0
    static GameCore::GameSummary::Instance * EditInstance();
    // XP2 declaration 0x2cbf6e0
    static const GameCore::GameSummary::Instance * GetInstance();
    // XP2 declaration 0x2cbf700
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cbf7d0
    static int32_t lGetDataSetCount(lua_State * L);
    // XP2 declaration 0x2cbf810
    static int32_t lGetDataSetName(lua_State * L);
    // XP2 declaration 0x2cbf890
    static int32_t lGetDataSetDisplayName(lua_State * L);
    // XP2 declaration 0x2cbf910
    static int32_t lGetDataSetDisplayDescription(lua_State * L);
    // XP2 declaration 0x2cbf990
    static int32_t lGetDataSetVisible(lua_State * L);
    // XP2 declaration 0x2cbf9e0
    static int32_t lCoalesceDataSet(lua_State * L);
    // XP2 declaration 0x2cbfbb0
    static int32_t lGetDataSetValues(lua_State * L);
    // XP2 declaration 0x2cbfd30
    static int32_t lGetDataSetValue(lua_State * L);
    // XP2 declaration 0x2cbfe00
    static int32_t lHasDataSetValues(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9560
    static const char* GetInstanceName() { return "GameSummary"; }
};

} // namespace GameCore::Lua
