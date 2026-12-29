#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Map { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IWorldBuilderMapManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager> {
    enum  { LAYER_TERRAIN = 0, LAYER_FEATURES = 1, LAYER_RESOURCES = 2, LAYER_IMPROVEMENTS = 3, LAYER_CONTINENTS = 4, LAYER_CITIES = 5, LAYER_DISTRICTS = 6, LAYER_BUILDINGS = 7, LAYER_RIVERS = 8, LAYER_MAX = 9, };
public:
    // XP2 declaration 0x2d42240
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2d450d0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2d42220
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2d42670
    static int32 lSetTerrainType(lua_State * L);
    // XP2 declaration 0x2d42790
    static int32 lSetContinentType(lua_State * L);
    // XP2 declaration 0x2d42830
    static int32 lSetFeatureType(lua_State * L);
    // XP2 declaration 0x2d42960
    static int32 lSetResourceType(lua_State * L);
    // XP2 declaration 0x2d42a30
    static int32 lSetImprovementType(lua_State * L);
    // XP2 declaration 0x2d42b10
    static int32 lSetRouteType(lua_State * L);
    // XP2 declaration 0x2d42bf0
    static int32 lEditRiver(lua_State * L);
    // XP2 declaration 0x2d42d00
    static int32 lDoesPlotBorderRiver(lua_State * L);
    // XP2 declaration 0x2d42d80
    static int32 lEditCliff(lua_State * L);
    // XP2 declaration 0x2d42e70
    static int32 lSetRevealed(lua_State * L);
    // XP2 declaration 0x2d42f30
    static int32 lSetAllRevealed(lua_State * L);
    // XP2 declaration 0x2d42fa0
    static int32 lGetPlotValue(lua_State * L);
    // XP2 declaration 0x2d430c0
    static int32 lSetPlotValue(lua_State * L);
    // XP2 declaration 0x2d43200
    static int32 lCanPlaceFeature(lua_State * L);
    // XP2 declaration 0x2d43380
    static int32 lCanPlaceResource(lua_State * L);
    // XP2 declaration 0x2d43470
    static int32 lCanPlaceImprovement(lua_State * L);
    // XP2 declaration 0x2d43580
    static int32 lGetFeaturePlacementPlotList(lua_State * L);
    // XP2 declaration 0x2d43720
    static int32 lIsImprovementPlaceable(lua_State * L);
    // XP2 declaration 0x2d43800
    static int32 lIsWonderTooClose(lua_State * L);
    // XP2 declaration 0x2d438c0
    static int32 lGetContinentPlots(lua_State * L);
    // XP2 declaration 0x2d439f0
    static int32 lGetDimensionsFromTiled(lua_State * L);
    // XP2 declaration 0x2d43bc0
    static int32 lLoadPlotsFromTiled(lua_State * L);
    // XP2 declaration 0x2d44f20
    static int32 lSetImprovementPillaged(lua_State * L);
    // XP2 declaration 0x2d45000
    static int32 lSetCoastalLowland(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IWorldBuilderMapManager::GetTypeName() { return "WorldBuilderMapManager"; }
}
