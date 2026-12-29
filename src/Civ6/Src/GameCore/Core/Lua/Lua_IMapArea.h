#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Area { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapArea : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance> {
public:
    // XP2 declaration 0x2cc4d60
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cc5360
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cc5530
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cc4fe0
    static int32 lIsNone(lua_State * L);
    // XP2 declaration 0x2cc5010
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2cc5040
    static int32 lGetPlotCount(lua_State * L);
    // XP2 declaration 0x2cc5160
    static int32 lGetResourceCount(lua_State * L);
    // XP2 declaration 0x2cc51b0
    static int32 lGetTotalResources(lua_State * L);
    // XP2 declaration 0x2cc51e0
    static int32 lGetImprovementCount(lua_State * L);
    // XP2 declaration 0x2cc5230
    static int32 lGetTotalImprovements(lua_State * L);
    // XP2 declaration 0x2cc5070
    static int32 lGetRiverEdgeCount(lua_State * L);
    // XP2 declaration 0x2cc5260
    static int32 lGetTotalNaturalWonders(lua_State * L);
    // XP2 declaration 0x2cc50a0
    static int32 lIsWater(lua_State * L);
    // XP2 declaration 0x2cc50d0
    static int32 lIsMountains(lua_State * L);
    // XP2 declaration 0x2cc5100
    static int32 lIsCanyons(lua_State * L);
    // XP2 declaration 0x2cc5130
    static int32 lHasNoFlatCoast(lua_State * L);
    // XP2 declaration 0x2cc5290
    static int32 lGetBoundaries(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IMapArea::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IMapArea::GetTypeName() { return "Area"; }
}
