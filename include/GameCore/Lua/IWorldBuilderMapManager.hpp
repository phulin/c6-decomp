#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IWorldBuilderMapManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager> {
public:
    // Linux XP2 RVA 0x2d42220
    static const char* GetTypeName() { return "WorldBuilderMapManager"; }
    // XP2 declaration 0x2d42240
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2d42670
    static int32_t lSetTerrainType(lua_State * L);
    // XP2 declaration 0x2d42790
    static int32_t lSetContinentType(lua_State * L);
    // XP2 declaration 0x2d42830
    static int32_t lSetFeatureType(lua_State * L);
    // XP2 declaration 0x2d42960
    static int32_t lSetResourceType(lua_State * L);
    // XP2 declaration 0x2d42a30
    static int32_t lSetImprovementType(lua_State * L);
    // XP2 declaration 0x2d42b10
    static int32_t lSetRouteType(lua_State * L);
    // XP2 declaration 0x2d42bf0
    static int32_t lEditRiver(lua_State * L);
    // XP2 declaration 0x2d42d00
    static int32_t lDoesPlotBorderRiver(lua_State * L);
    // XP2 declaration 0x2d42d80
    static int32_t lEditCliff(lua_State * L);
    // XP2 declaration 0x2d42e70
    static int32_t lSetRevealed(lua_State * L);
    // XP2 declaration 0x2d42f30
    static int32_t lSetAllRevealed(lua_State * L);
    // XP2 declaration 0x2d42fa0
    static int32_t lGetPlotValue(lua_State * L);
    // XP2 declaration 0x2d430c0
    static int32_t lSetPlotValue(lua_State * L);
    // XP2 declaration 0x2d43200
    static int32_t lCanPlaceFeature(lua_State * L);
    // XP2 declaration 0x2d43380
    static int32_t lCanPlaceResource(lua_State * L);
    // XP2 declaration 0x2d43470
    static int32_t lCanPlaceImprovement(lua_State * L);
    // XP2 declaration 0x2d43580
    static int32_t lGetFeaturePlacementPlotList(lua_State * L);
    // XP2 declaration 0x2d43720
    static int32_t lIsImprovementPlaceable(lua_State * L);
    // XP2 declaration 0x2d43800
    static int32_t lIsWonderTooClose(lua_State * L);
    // XP2 declaration 0x2d438c0
    static int32_t lGetContinentPlots(lua_State * L);
    // XP2 declaration 0x2d439f0
    static int32_t lGetDimensionsFromTiled(lua_State * L);
    // XP2 declaration 0x2d43bc0
    static int32_t lLoadPlotsFromTiled(lua_State * L);
    // XP2 declaration 0x2d44f20
    static int32_t lSetImprovementPillaged(lua_State * L);
    // XP2 declaration 0x2d45000
    static int32_t lSetCoastalLowland(lua_State * L);
public:
    // Linux XP2 RVA 0x2d450d0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
