#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameSummary { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameSummary : public GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance> {
public:
    // XP2 declaration 0x2ce9560
    static const char * GetInstanceName();
    // XP2 declaration 0x2cbf6c0
    static GameCore::GameSummary::Instance * EditInstance();
    // XP2 declaration 0x2cbf6e0
    static const GameCore::GameSummary::Instance * GetInstance();
    // XP2 declaration 0x2cbf700
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cbf7d0
    static int32 lGetDataSetCount(lua_State * L);
    // XP2 declaration 0x2cbf810
    static int32 lGetDataSetName(lua_State * L);
    // XP2 declaration 0x2cbf890
    static int32 lGetDataSetDisplayName(lua_State * L);
    // XP2 declaration 0x2cbf910
    static int32 lGetDataSetDisplayDescription(lua_State * L);
    // XP2 declaration 0x2cbf990
    static int32 lGetDataSetVisible(lua_State * L);
    // XP2 declaration 0x2cbf9e0
    static int32 lCoalesceDataSet(lua_State * L);
    // XP2 declaration 0x2cbfbb0
    static int32 lGetDataSetValues(lua_State * L);
    // XP2 declaration 0x2cbfe00
    static int32 lHasDataSetValues(lua_State * L);
    // XP2 declaration 0x2cbfd30
    static int32 lGetDataSetValue(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IGameSummary::GetInstanceName() { return "GameSummary"; }
}
