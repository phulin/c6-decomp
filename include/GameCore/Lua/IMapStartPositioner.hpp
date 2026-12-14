#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapStartPositioner : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner> {
public:
    // XP2 declaration 0x2ccca40
    static GameCore::Map::StartPositioner * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccca50
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cccb70
    static int32_t lDivideMapIntoMajorRegions(lua_State * L);
    // XP2 declaration 0x2cccbf0
    static int32_t lDivideMapIntoMinorRegions(lua_State * L);
    // XP2 declaration 0x2cccc20
    static int32_t lMarkMajorRegionUsed(lua_State * L);
    // XP2 declaration 0x2cccc50
    static int32_t lGetNumMajorCivStarts(lua_State * L);
    // XP2 declaration 0x2cccc90
    static int32_t lGetNumMinorCivStarts(lua_State * L);
    // XP2 declaration 0x2ccccd0
    static int32_t lGetMajorCivStartInfo(lua_State * L);
    // XP2 declaration 0x2cccee0
    static int32_t lGetMinorCivStartInfo(lua_State * L);
    // XP2 declaration 0x2ccd0f0
    static int32_t lGetMajorCivStartPlots(lua_State * L);
    // XP2 declaration 0x2ccd280
    static int32_t lGetMinorCivStartPlots(lua_State * L);
    // XP2 declaration 0x2ccd410
    static int32_t lGetPlotFertility(lua_State * L);
    // XP2 declaration 0x2ccd490
    static int32_t lGetTotalOceanStartCandidates(lua_State * L);
    // XP2 declaration 0x2ccd4e0
    static int32_t lPlaceOceanStartCivs(lua_State * L);
    // XP2 declaration 0x2ccd610
    static int32_t lGetOceanStartTile(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce93e0
    static const char* GetInstanceName() { return "StartPositioner"; }
};

} // namespace GameCore::Lua
