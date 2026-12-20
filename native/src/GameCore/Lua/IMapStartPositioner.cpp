#include "GameCore/Lua/IMapStartPositioner.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "lua_State.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"
#include "GameCore/Map/Instance.hpp"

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

// Linux XP2 RVA 0x2cccb70
int32 IMapStartPositioner::lDivideMapIntoMajorRegions(lua_State* L) {
    const int count = int(luaL_checkinteger(L, 1));
    const auto major = std::uint32_t(luaL_checkinteger(L, 2));
    const auto minor = std::uint32_t(luaL_checkinteger(L, 3));
    const bool largest = lua_toboolean(L, 4);
    Context::Globals::EditMap()->GetStartPositioner().DivideMapIntoMajorRegions(count, major, minor, largest);
    return 0;
}

// Linux XP2 RVA 0x2cccbf0
int32 IMapStartPositioner::lDivideMapIntoMinorRegions(lua_State* L) {
    const int count = int(luaL_checkinteger(L, 1));
    Context::Globals::EditMap()->GetStartPositioner().DivideMapIntoMinorRegions(count);
    return 0;
}

// Linux XP2 RVA 0x2cccc20
int32 IMapStartPositioner::lMarkMajorRegionUsed(lua_State* L) {
    const int index = luaL_checkinteger(L, 1);
    Context::Globals::EditMap()->GetStartPositioner().MarkMajorRegionUsed(index);
    return 0;
}

// Linux XP2 RVA 0x2cccc50
int32 IMapStartPositioner::lGetNumMajorCivStarts(lua_State* L) {
    lua_pushinteger(L, int(Context::Globals::EditMap()->GetStartPositioner().GetMajorStartRegions().size()));
    return 1;
}

// Linux XP2 RVA 0x2cccc90
int32 IMapStartPositioner::lGetNumMinorCivStarts(lua_State* L) {
    lua_pushinteger(L, int(Context::Globals::EditMap()->GetStartPositioner().GetMinorStartRegions().size()));
    return 1;
}

} // namespace GameCore::Lua
