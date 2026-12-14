#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapRiverManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager">> {
public:
    // XP2 declaration 0x2ccaeb0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ccb040
    // DWARF: static int32 lGetNumRivers(lua_State * L);
    static int32_t lGetNumRivers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb070
    // DWARF: static int32 lGetRiverTypeAtIndex(lua_State * L);
    static int32_t lGetRiverTypeAtIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb0b0
    // DWARF: static int32 lGetRiverIDAtIndex(lua_State * L);
    static int32_t lGetRiverIDAtIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb0f0
    // DWARF: static int32 lGetRiverIndexByID(lua_State * L);
    static int32_t lGetRiverIndexByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb130
    // DWARF: static int32 lIsFlooded(lua_State * L);
    static int32_t lIsFlooded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb1e0
    // DWARF: static int32 lGetRiverType(lua_State * L);
    static int32_t lGetRiverType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb290
    // DWARF: static int32 lGetRiverTypes(lua_State * L);
    static int32_t lGetRiverTypes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb390
    // DWARF: static int32 lGetRiverName(lua_State * L);
    static int32_t lGetRiverName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb440
    // DWARF: static int32 lGetRiverNameByType(lua_State * L);
    static int32_t lGetRiverNameByType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb4d0
    // DWARF: static int32 lGetFloodplainLocation(lua_State * L);
    static int32_t lGetFloodplainLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb540
    // DWARF: static int32 lGetFloodplainPlots(lua_State * L);
    static int32_t lGetFloodplainPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb620
    // DWARF: static int32 lGetNumFloodableRivers(lua_State * L);
    static int32_t lGetNumFloodableRivers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb650
    // DWARF: static int32 lGetNumFloods(lua_State * L);
    static int32_t lGetNumFloods(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb680
    // DWARF: static int32 lGetRiverForFloodplain(lua_State * L);
    static int32_t lGetRiverForFloodplain(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb6e0
    // DWARF: static int32 lCanBeFlooded(lua_State * L);
    static int32_t lCanBeFlooded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb740
    // DWARF: static int32 lEnumerateRivers(lua_State * L);
    static int32_t lEnumerateRivers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb940
    // DWARF: static int32 lGetRiverByIndex(lua_State * L);
    static int32_t lGetRiverByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccb970
    // DWARF: static int32 lGetRiverByID(lua_State * L);
    static int32_t lGetRiverByID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9c50
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
