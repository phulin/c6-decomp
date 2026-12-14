#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapTerrainBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder> {
public:
    // XP2 declaration 0x2ccd720
    static GameCore::Map::Terrain::Builder * GetInstance(lua_State *, int);
    static void RegisterMembers(lua_State * L);
protected:
    static int32_t lSetTerrainType(lua_State* L);
    static int32_t lSetNEOfRiver(lua_State* L);
    static int32_t lSetWOfRiver(lua_State* L);
    static int32_t lSetNWOfRiver(lua_State* L);
    static int32_t lGetRandomNumber(lua_State* L);
    static int32_t lSetFeatureType(lua_State* L);
    static int32_t lSetMultiPlotFeatureType(lua_State* L);
    static int32_t lCanHaveFeature(lua_State* L);
    static int32_t lGetFeaturePlacementPlotList(lua_State* L);
    static int32_t lGetAdjacentFeatureCount(lua_State* L);
    // XP2 declaration 0x2ccde10
    static int32_t lGetInlandCorner(lua_State * L);
    // XP2 declaration 0x2cce190
    static int32_t lSetNEOfCliff(lua_State * L);
    // XP2 declaration 0x2cce1e0
    static int32_t lSetWOfCliff(lua_State * L);
    // XP2 declaration 0x2cce230
    static int32_t lSetNWOfCliff(lua_State * L);
    // XP2 declaration 0x2cce280
    static int32_t lSetContinentType(lua_State * L);
    // XP2 declaration 0x2cce320
    static int32_t lGetFractalFlags(lua_State * L);
    // XP2 declaration 0x2cce3b0
    static int32_t lAnalyzeChokepoints(lua_State * L);
    // XP2 declaration 0x2cce3d0
    static int32_t lStampContinents(lua_State * L);
    // XP2 declaration 0x2cce3f0
    static int32_t lAddCoastalLowland(lua_State * L);
    // XP2 declaration 0x2cce440
    static int32_t lAddIce(lua_State * L);
    // XP2 declaration 0x2cce480
    static int32_t lGenerateFloodplains(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce92e0
    static const char* GetInstanceName() { return "TerrainBuilder"; }
};

} // namespace GameCore::Lua
