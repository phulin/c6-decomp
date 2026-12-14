#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapTerritory : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance">> {
public:
    // XP2 declaration 0x2ccef80
    static const char * GetTypeName();
    // XP2 declaration 0x2ccef90
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ccf220
    // DWARF: static int32 lIsNone(lua_State * L);
    static int32_t lIsNone(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf250
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf280
    // DWARF: static int32 lGetTerrainClass(lua_State * L);
    static int32_t lGetTerrainClass(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf2b0
    // DWARF: static int32 lGetPlotCount(lua_State * L);
    static int32_t lGetPlotCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf2e0
    // DWARF: static int32 lGetFeatureCount(lua_State * L);
    static int32_t lGetFeatureCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf330
    // DWARF: static int32 lGetTotalFeatures(lua_State * L);
    static int32_t lGetTotalFeatures(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf360
    // DWARF: static int32 lGetRiverEdgeCount(lua_State * L);
    static int32_t lGetRiverEdgeCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf390
    // DWARF: static int32 lGetTotalNaturalWonders(lua_State * L);
    static int32_t lGetTotalNaturalWonders(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf3c0
    // DWARF: static int32 lIsLake(lua_State * L);
    static int32_t lIsLake(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf3f0
    // DWARF: static int32 lIsSea(lua_State * L);
    static int32_t lIsSea(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf420
    // DWARF: static int32 lGetBoundaries(lua_State * L);
    static int32_t lGetBoundaries(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf490
    // DWARF: static int32 lGetCentroid(lua_State * L);
    static int32_t lGetCentroid(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf4e0
    // DWARF: static int32 lGetName(lua_State * L);
    static int32_t lGetName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccf570
    // DWARF: static int32 lSetName(lua_State * L);
    static int32_t lSetName(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ccf5f0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
