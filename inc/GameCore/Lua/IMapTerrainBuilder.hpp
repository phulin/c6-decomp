#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Lua/StaticInstance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IMapTerrainBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder> {
public:
    // XP2 declaration 0x2ce92e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccd720
    static GameCore::Map::Terrain::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccd730
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccd900
    static int32 lSetTerrainType(lua_State * L);
    // XP2 declaration 0x2ccd960
    static int32 lSetFeatureType(lua_State * L);
    // XP2 declaration 0x2ccd9c0
    static int32 lSetMultiPlotFeatureType(lua_State * L);
    // XP2 declaration 0x2ccdb40
    static int32 lCanHaveFeature(lua_State * L);
    // XP2 declaration 0x2ccdc10
    static int32 lGetFeaturePlacementPlotList(lua_State * L);
    // XP2 declaration 0x2ccdd40
    static int32 lGetAdjacentFeatureCount(lua_State * L);
    // XP2 declaration 0x2ccde10
    static int32 lGetInlandCorner(lua_State * L);
    // XP2 declaration 0x2ccde60
    static int32 lSetNEOfRiver(lua_State * L);
    // XP2 declaration 0x2ccdf70
    static int32 lSetWOfRiver(lua_State * L);
    // XP2 declaration 0x2cce080
    static int32 lSetNWOfRiver(lua_State * L);
    // XP2 declaration 0x2cce190
    static int32 lSetNEOfCliff(lua_State * L);
    // XP2 declaration 0x2cce1e0
    static int32 lSetWOfCliff(lua_State * L);
    // XP2 declaration 0x2cce230
    static int32 lSetNWOfCliff(lua_State * L);
    // XP2 declaration 0x2cce280
    static int32 lSetContinentType(lua_State * L);
    // XP2 declaration 0x2cce2d0
    static int32 lGetRandomNumber(lua_State * L);
    // XP2 declaration 0x2cce320
    static int32 lGetFractalFlags(lua_State * L);
    // XP2 declaration 0x2cce3b0
    static int32 lAnalyzeChokepoints(lua_State * L);
    // XP2 declaration 0x2cce3d0
    static int32 lStampContinents(lua_State * L);
    // XP2 declaration 0x2cce3f0
    static int32 lAddCoastalLowland(lua_State * L);
    // XP2 declaration 0x2cce440
    static int32 lAddIce(lua_State * L);
    // XP2 declaration 0x2cce480
    static int32 lGenerateFloodplains(lua_State * L);
public:
    // XP2 declaration 0x2cce4e0
    static bool GetFeatureParameters(lua_State * L, int iNextParam, GameCore::Map::Terrain::Builder::FeatureParam & kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions & kOptions);
};

} // namespace GameCore::Lua
