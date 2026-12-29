#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameSummary { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IHallofFame : public GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance> {
public:
    // XP2 declaration 0x2ce95e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc1560
    static GameCore::GameSummary::Instance * EditInstance();
    // XP2 declaration 0x2cc1580
    static const GameCore::GameSummary::Instance * GetInstance();
    // XP2 declaration 0x2cc15a0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc1760
    static int32 lGetRulesetTypes(lua_State * L);
    // XP2 declaration 0x2cc1960
    static int32 lSetRulesetType(lua_State * L);
    // XP2 declaration 0x2cc19f0
    static int32 lCreateObject(lua_State * L);
    // XP2 declaration 0x2cc1ae0
    static int32 lGetObjects(lua_State * L);
    // XP2 declaration 0x2cc1e60
    static int32 lGetCityObject(lua_State * L);
    // XP2 declaration 0x2cc1f20
    static int32 lGetPlayerObject(lua_State * L);
    // XP2 declaration 0x2cc1f70
    static int32 lFindDataPoint(lua_State * L);
    // XP2 declaration 0x2cc2090
    static int32 lGetOrCreateDataPoint(lua_State * L);
    // XP2 declaration 0x2cc21a0
    static int32 lGetDataPoints(lua_State * L);
    // XP2 declaration 0x2cc23b0
    static int32 lSetDataPoint(lua_State * L);
    // XP2 declaration 0x2cc2640
    static int32 lUpdateDataPoint(lua_State * L);
    // XP2 declaration 0x2cc2810
    static int32 lLookupDataPoint(lua_State * L);
    // XP2 declaration 0x2cc2990
    static int32 lFindDataSet(lua_State * L);
    // XP2 declaration 0x2cc2ab0
    static int32 lGetOrCreateDataSet(lua_State * L);
    // XP2 declaration 0x2cc2bc0
    static int32 lGetDataSets(lua_State * L);
    // XP2 declaration 0x2cc2dd0
    static int32 lGetDataSetValue(lua_State * L);
    // XP2 declaration 0x2cc2e50
    static int32 lGetLastDataSetValue(lua_State * L);
    // XP2 declaration 0x2cc2ee0
    static int32 lSetDataSetValue(lua_State * L);
    // XP2 declaration 0x2cc2f50
    static int32 lAdjustDataSetValue(lua_State * L);
    // XP2 declaration 0x2cc2fe0
    static int32 lLookupDataSet(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IHallofFame::GetInstanceName() { return "GameSummary"; }
}
