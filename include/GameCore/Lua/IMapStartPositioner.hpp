#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapStartPositioner : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner> {
public:
    static GameCore::Map::StartPositioner * GetInstance(lua_State *, int);
    static void RegisterMembers(lua_State * L);
protected:
    static int32_t lDivideMapIntoMajorRegions(lua_State* L);
    static int32_t lDivideMapIntoMinorRegions(lua_State* L);
    static int32_t lMarkMajorRegionUsed(lua_State* L);
    static int32_t lGetNumMajorCivStarts(lua_State* L);
    static int32_t lGetNumMinorCivStarts(lua_State* L);
    static int32_t lGetMajorCivStartInfo(lua_State* L);
    static int32_t lGetMinorCivStartInfo(lua_State* L);
    static int32_t lGetMajorCivStartPlots(lua_State* L);
    static int32_t lGetMinorCivStartPlots(lua_State* L);
    static int32_t lGetPlotFertility(lua_State* L);
    static int32_t lGetTotalOceanStartCandidates(lua_State * L);
    static int32_t lPlaceOceanStartCivs(lua_State * L);
    static int32_t lGetOceanStartTile(lua_State * L);
public:
    static const char* GetInstanceName();
};

} // namespace GameCore::Lua
