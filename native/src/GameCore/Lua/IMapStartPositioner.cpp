#include "GameCore/Lua/IMapStartPositioner.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccca50
void IMapStartPositioner::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lDivideMapIntoMajorRegions, "DivideMapIntoMajorRegions");
    RegisterMethod(L, lDivideMapIntoMinorRegions, "DivideMapIntoMinorRegions");
    RegisterMethod(L, lMarkMajorRegionUsed, "MarkMajorRegionUsed");
    RegisterMethod(L, lGetNumMajorCivStarts, "GetNumMajorCivStarts");
    RegisterMethod(L, lGetNumMinorCivStarts, "GetNumMinorCivStarts");
    RegisterMethod(L, lGetMajorCivStartInfo, "GetMajorCivStartInfo");
    RegisterMethod(L, lGetMinorCivStartInfo, "GetMinorCivStartInfo");
    RegisterMethod(L, lGetMajorCivStartPlots, "GetMajorCivStartPlots");
    RegisterMethod(L, lGetMinorCivStartPlots, "GetMinorCivStartPlots");
    RegisterMethod(L, lGetPlotFertility, "GetPlotFertility");
    RegisterMethod(L, lGetTotalOceanStartCandidates, "GetTotalOceanStartCandidates");
    RegisterMethod(L, lPlaceOceanStartCivs, "PlaceOceanStartCivs");
    RegisterMethod(L, lGetOceanStartTile, "GetOceanStartTile");
}

// Linux XP2 RVA 0x2ce93e0
const char * IMapStartPositioner::GetInstanceName() { return "StartPositioner"; }

} // namespace GameCore::Lua
