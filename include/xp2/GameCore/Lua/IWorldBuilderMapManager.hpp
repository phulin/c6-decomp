#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IWorldBuilderMapManager : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager">> {
public:
    // XP2 declaration 0x2d42220
    static const char * GetTypeName();
    // XP2 declaration 0x2d42240
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2d42670
    // DWARF: static int32 lSetTerrainType(lua_State * L);
    static int32_t lSetTerrainType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42790
    // DWARF: static int32 lSetContinentType(lua_State * L);
    static int32_t lSetContinentType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42830
    // DWARF: static int32 lSetFeatureType(lua_State * L);
    static int32_t lSetFeatureType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42960
    // DWARF: static int32 lSetResourceType(lua_State * L);
    static int32_t lSetResourceType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42a30
    // DWARF: static int32 lSetImprovementType(lua_State * L);
    static int32_t lSetImprovementType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42b10
    // DWARF: static int32 lSetRouteType(lua_State * L);
    static int32_t lSetRouteType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42bf0
    // DWARF: static int32 lEditRiver(lua_State * L);
    static int32_t lEditRiver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42d00
    // DWARF: static int32 lDoesPlotBorderRiver(lua_State * L);
    static int32_t lDoesPlotBorderRiver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42d80
    // DWARF: static int32 lEditCliff(lua_State * L);
    static int32_t lEditCliff(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42e70
    // DWARF: static int32 lSetRevealed(lua_State * L);
    static int32_t lSetRevealed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42f30
    // DWARF: static int32 lSetAllRevealed(lua_State * L);
    static int32_t lSetAllRevealed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d42fa0
    // DWARF: static int32 lGetPlotValue(lua_State * L);
    static int32_t lGetPlotValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d430c0
    // DWARF: static int32 lSetPlotValue(lua_State * L);
    static int32_t lSetPlotValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d43200
    // DWARF: static int32 lCanPlaceFeature(lua_State * L);
    static int32_t lCanPlaceFeature(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d43380
    // DWARF: static int32 lCanPlaceResource(lua_State * L);
    static int32_t lCanPlaceResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d43470
    // DWARF: static int32 lCanPlaceImprovement(lua_State * L);
    static int32_t lCanPlaceImprovement(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d43580
    // DWARF: static int32 lGetFeaturePlacementPlotList(lua_State * L);
    static int32_t lGetFeaturePlacementPlotList(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d43720
    // DWARF: static int32 lIsImprovementPlaceable(lua_State * L);
    static int32_t lIsImprovementPlaceable(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d43800
    // DWARF: static int32 lIsWonderTooClose(lua_State * L);
    static int32_t lIsWonderTooClose(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d438c0
    // DWARF: static int32 lGetContinentPlots(lua_State * L);
    static int32_t lGetContinentPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d439f0
    // DWARF: static int32 lGetDimensionsFromTiled(lua_State * L);
    static int32_t lGetDimensionsFromTiled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d43bc0
    // DWARF: static int32 lLoadPlotsFromTiled(lua_State * L);
    static int32_t lLoadPlotsFromTiled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d44f20
    // DWARF: static int32 lSetImprovementPillaged(lua_State * L);
    static int32_t lSetImprovementPillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d45000
    // DWARF: static int32 lSetCoastalLowland(lua_State * L);
    static int32_t lSetCoastalLowland(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d450d0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
