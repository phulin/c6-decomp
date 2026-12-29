#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class StartPositioner; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapStartPositioner : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner> {
public:
    // XP2 declaration 0x2ce93e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccca40
    static GameCore::Map::StartPositioner * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccca50
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cccb70
    static int32 lDivideMapIntoMajorRegions(lua_State * L);
    // XP2 declaration 0x2cccbf0
    static int32 lDivideMapIntoMinorRegions(lua_State * L);
    // XP2 declaration 0x2cccc20
    static int32 lMarkMajorRegionUsed(lua_State * L);
    // XP2 declaration 0x2cccc50
    static int32 lGetNumMajorCivStarts(lua_State * L);
    // XP2 declaration 0x2cccc90
    static int32 lGetNumMinorCivStarts(lua_State * L);
    // XP2 declaration 0x2ccccd0
    static int32 lGetMajorCivStartInfo(lua_State * L);
    // XP2 declaration 0x2cccee0
    static int32 lGetMinorCivStartInfo(lua_State * L);
    // XP2 declaration 0x2ccd0f0
    static int32 lGetMajorCivStartPlots(lua_State * L);
    // XP2 declaration 0x2ccd280
    static int32 lGetMinorCivStartPlots(lua_State * L);
    // XP2 declaration 0x2ccd410
    static int32 lGetPlotFertility(lua_State * L);
    // XP2 declaration 0x2ccd490
    static int32 lGetTotalOceanStartCandidates(lua_State * L);
    // XP2 declaration 0x2ccd4e0
    static int32 lPlaceOceanStartCivs(lua_State * L);
    // XP2 declaration 0x2ccd610
    static int32 lGetOceanStartTile(lua_State * L);
};

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/Functions.hpp"
namespace GameCore::Lua {
inline const char * IMapStartPositioner::GetInstanceName() { return "StartPositioner"; }
}
namespace GameCore::Lua {
inline Map::StartPositioner* IMapStartPositioner::GetInstance(lua_State*, int) {
    return &Context::Globals::EditMap()->GetStartPositioner();
}
}
