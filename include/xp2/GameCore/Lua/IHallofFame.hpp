#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IHallofFame : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance">> {
public:
    // XP2 declaration 0x2cc1560
    static GameCore::GameSummary::Instance * EditInstance();
    // XP2 declaration 0x2cc1580
    static const GameCore::GameSummary::Instance * GetInstance();
    // XP2 declaration 0x2cc15a0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cc1760
    // DWARF: static int32 lGetRulesetTypes(lua_State * L);
    static int32_t lGetRulesetTypes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc1960
    // DWARF: static int32 lSetRulesetType(lua_State * L);
    static int32_t lSetRulesetType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc19f0
    // DWARF: static int32 lCreateObject(lua_State * L);
    static int32_t lCreateObject(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc1ae0
    // DWARF: static int32 lGetObjects(lua_State * L);
    static int32_t lGetObjects(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc1e60
    // DWARF: static int32 lGetCityObject(lua_State * L);
    static int32_t lGetCityObject(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc1f20
    // DWARF: static int32 lGetPlayerObject(lua_State * L);
    static int32_t lGetPlayerObject(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc1f70
    // DWARF: static int32 lFindDataPoint(lua_State * L);
    static int32_t lFindDataPoint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2090
    // DWARF: static int32 lGetOrCreateDataPoint(lua_State * L);
    static int32_t lGetOrCreateDataPoint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc21a0
    // DWARF: static int32 lGetDataPoints(lua_State * L);
    static int32_t lGetDataPoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc23b0
    // DWARF: static int32 lSetDataPoint(lua_State * L);
    static int32_t lSetDataPoint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2640
    // DWARF: static int32 lUpdateDataPoint(lua_State * L);
    static int32_t lUpdateDataPoint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2810
    // DWARF: static int32 lLookupDataPoint(lua_State * L);
    static int32_t lLookupDataPoint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2990
    // DWARF: static int32 lFindDataSet(lua_State * L);
    static int32_t lFindDataSet(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2ab0
    // DWARF: static int32 lGetOrCreateDataSet(lua_State * L);
    static int32_t lGetOrCreateDataSet(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2bc0
    // DWARF: static int32 lGetDataSets(lua_State * L);
    static int32_t lGetDataSets(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2dd0
    // DWARF: static int32 lGetDataSetValue(lua_State * L);
    static int32_t lGetDataSetValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2e50
    // DWARF: static int32 lGetLastDataSetValue(lua_State * L);
    static int32_t lGetLastDataSetValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2ee0
    // DWARF: static int32 lSetDataSetValue(lua_State * L);
    static int32_t lSetDataSetValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2f50
    // DWARF: static int32 lAdjustDataSetValue(lua_State * L);
    static int32_t lAdjustDataSetValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc2fe0
    // DWARF: static int32 lLookupDataSet(lua_State * L);
    static int32_t lLookupDataSet(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce95e0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
