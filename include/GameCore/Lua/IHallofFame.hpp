#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IHallofFame : public GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance> {
public:
    // XP2 declaration 0x2cc1560
    static GameCore::GameSummary::Instance * EditInstance();
    // XP2 declaration 0x2cc1580
    static const GameCore::GameSummary::Instance * GetInstance();
    // XP2 declaration 0x2cc15a0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc1760
    static int32_t lGetRulesetTypes(lua_State * L);
    // XP2 declaration 0x2cc1960
    static int32_t lSetRulesetType(lua_State * L);
    // XP2 declaration 0x2cc19f0
    static int32_t lCreateObject(lua_State * L);
    // XP2 declaration 0x2cc1ae0
    static int32_t lGetObjects(lua_State * L);
    // XP2 declaration 0x2cc1e60
    static int32_t lGetCityObject(lua_State * L);
    // XP2 declaration 0x2cc1f20
    static int32_t lGetPlayerObject(lua_State * L);
    // XP2 declaration 0x2cc1f70
    static int32_t lFindDataPoint(lua_State * L);
    // XP2 declaration 0x2cc2090
    static int32_t lGetOrCreateDataPoint(lua_State * L);
    // XP2 declaration 0x2cc21a0
    static int32_t lGetDataPoints(lua_State * L);
    // XP2 declaration 0x2cc23b0
    static int32_t lSetDataPoint(lua_State * L);
    // XP2 declaration 0x2cc2640
    static int32_t lUpdateDataPoint(lua_State * L);
    // XP2 declaration 0x2cc2810
    static int32_t lLookupDataPoint(lua_State * L);
    // XP2 declaration 0x2cc2990
    static int32_t lFindDataSet(lua_State * L);
    // XP2 declaration 0x2cc2ab0
    static int32_t lGetOrCreateDataSet(lua_State * L);
    // XP2 declaration 0x2cc2bc0
    static int32_t lGetDataSets(lua_State * L);
    // XP2 declaration 0x2cc2dd0
    static int32_t lGetDataSetValue(lua_State * L);
    // XP2 declaration 0x2cc2e50
    static int32_t lGetLastDataSetValue(lua_State * L);
    // XP2 declaration 0x2cc2ee0
    static int32_t lSetDataSetValue(lua_State * L);
    // XP2 declaration 0x2cc2f50
    static int32_t lAdjustDataSetValue(lua_State * L);
    // XP2 declaration 0x2cc2fe0
    static int32_t lLookupDataSet(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce95e0
    static const char* GetInstanceName() { return "GameSummary"; }
};

} // namespace GameCore::Lua
