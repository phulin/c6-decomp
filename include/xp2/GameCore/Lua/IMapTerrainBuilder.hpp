#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapTerrainBuilder : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder">> {
public:
    // XP2 declaration 0x2ccd720
    // DWARF: static GameCore::Map::Terrain::Builder * GetInstance(lua_State *, int);
    static GameCore::Map::Terrain::Builder * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ccd730
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ccde10
    // DWARF: static int32 lGetInlandCorner(lua_State * L);
    static int32_t lGetInlandCorner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce190
    // DWARF: static int32 lSetNEOfCliff(lua_State * L);
    static int32_t lSetNEOfCliff(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce1e0
    // DWARF: static int32 lSetWOfCliff(lua_State * L);
    static int32_t lSetWOfCliff(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce230
    // DWARF: static int32 lSetNWOfCliff(lua_State * L);
    static int32_t lSetNWOfCliff(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce280
    // DWARF: static int32 lSetContinentType(lua_State * L);
    static int32_t lSetContinentType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce320
    // DWARF: static int32 lGetFractalFlags(lua_State * L);
    static int32_t lGetFractalFlags(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce3b0
    // DWARF: static int32 lAnalyzeChokepoints(lua_State * L);
    static int32_t lAnalyzeChokepoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce3d0
    // DWARF: static int32 lStampContinents(lua_State * L);
    static int32_t lStampContinents(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce3f0
    // DWARF: static int32 lAddCoastalLowland(lua_State * L);
    static int32_t lAddCoastalLowland(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce440
    // DWARF: static int32 lAddIce(lua_State * L);
    static int32_t lAddIce(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce480
    // DWARF: static int32 lGenerateFloodplains(lua_State * L);
    static int32_t lGenerateFloodplains(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce92e0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
