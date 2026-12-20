#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccd730
void IMapTerrainBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetTerrainType, "SetTerrainType");
    RegisterMethod(L, lSetFeatureType, "SetFeatureType");
    RegisterMethod(L, lSetMultiPlotFeatureType, "SetMultiPlotFeatureType");
    RegisterMethod(L, lCanHaveFeature, "CanHaveFeature");
    RegisterMethod(L, lGetFeaturePlacementPlotList, "GetFeaturePlacementPlotList");
    RegisterMethod(L, lGetAdjacentFeatureCount, "GetAdjacentFeatureCount");
    RegisterMethod(L, lGetInlandCorner, "GetInlandCorner");
    RegisterMethod(L, lSetNEOfRiver, "SetNEOfRiver");
    RegisterMethod(L, lSetWOfRiver, "SetWOfRiver");
    RegisterMethod(L, lSetNWOfRiver, "SetNWOfRiver");
    RegisterMethod(L, lSetNEOfCliff, "SetNEOfCliff");
    RegisterMethod(L, lSetWOfCliff, "SetWOfCliff");
    RegisterMethod(L, lSetNWOfCliff, "SetNWOfCliff");
    RegisterMethod(L, lSetContinentType, "SetContinentType");
    RegisterMethod(L, lGetRandomNumber, "GetRandomNumber");
    RegisterMethod(L, lGetFractalFlags, "GetFractalFlags");
    RegisterMethod(L, lAnalyzeChokepoints, "AnalyzeChokepoints");
    RegisterMethod(L, lStampContinents, "StampContinents");
    RegisterMethod(L, lAddCoastalLowland, "AddCoastalLowland");
    RegisterMethod(L, lAddIce, "AddIce");
    RegisterMethod(L, lGenerateFloodplains, "GenerateFloodplains");
}

// Linux XP2 RVA 0x2ce92e0
const char * IMapTerrainBuilder::GetInstanceName() { return "TerrainBuilder"; }

} // namespace GameCore::Lua
