#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapStartPositioner : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner">> {
public:
    // XP2 declaration 0x2ccca40
    // DWARF: static GameCore::Map::StartPositioner * GetInstance(lua_State *, int);
    static GameCore::Map::StartPositioner * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ccca50
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cccb70
    // DWARF: static int32 lDivideMapIntoMajorRegions(lua_State * L);
    static int32_t lDivideMapIntoMajorRegions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cccbf0
    // DWARF: static int32 lDivideMapIntoMinorRegions(lua_State * L);
    static int32_t lDivideMapIntoMinorRegions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cccc20
    // DWARF: static int32 lMarkMajorRegionUsed(lua_State * L);
    static int32_t lMarkMajorRegionUsed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cccc50
    // DWARF: static int32 lGetNumMajorCivStarts(lua_State * L);
    static int32_t lGetNumMajorCivStarts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cccc90
    // DWARF: static int32 lGetNumMinorCivStarts(lua_State * L);
    static int32_t lGetNumMinorCivStarts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccccd0
    // DWARF: static int32 lGetMajorCivStartInfo(lua_State * L);
    static int32_t lGetMajorCivStartInfo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cccee0
    // DWARF: static int32 lGetMinorCivStartInfo(lua_State * L);
    static int32_t lGetMinorCivStartInfo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccd0f0
    // DWARF: static int32 lGetMajorCivStartPlots(lua_State * L);
    static int32_t lGetMajorCivStartPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccd280
    // DWARF: static int32 lGetMinorCivStartPlots(lua_State * L);
    static int32_t lGetMinorCivStartPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccd410
    // DWARF: static int32 lGetPlotFertility(lua_State * L);
    static int32_t lGetPlotFertility(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccd490
    // DWARF: static int32 lGetTotalOceanStartCandidates(lua_State * L);
    static int32_t lGetTotalOceanStartCandidates(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccd4e0
    // DWARF: static int32 lPlaceOceanStartCivs(lua_State * L);
    static int32_t lPlaceOceanStartCivs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccd610
    // DWARF: static int32 lGetOceanStartTile(lua_State * L);
    static int32_t lGetOceanStartTile(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce93e0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
