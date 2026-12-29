#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Territory { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapTerritory : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance> {
public:
    // XP2 declaration 0x2ccef90
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ccf5f0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ccef80
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ccf220
    static int32 lIsNone(lua_State * L);
    // XP2 declaration 0x2ccf250
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2ccf280
    static int32 lGetTerrainClass(lua_State * L);
    // XP2 declaration 0x2ccf2b0
    static int32 lGetPlotCount(lua_State * L);
    // XP2 declaration 0x2ccf2e0
    static int32 lGetFeatureCount(lua_State * L);
    // XP2 declaration 0x2ccf330
    static int32 lGetTotalFeatures(lua_State * L);
    // XP2 declaration 0x2ccf360
    static int32 lGetRiverEdgeCount(lua_State * L);
    // XP2 declaration 0x2ccf390
    static int32 lGetTotalNaturalWonders(lua_State * L);
    // XP2 declaration 0x2ccf3c0
    static int32 lIsLake(lua_State * L);
    // XP2 declaration 0x2ccf3f0
    static int32 lIsSea(lua_State * L);
    // XP2 declaration 0x2ccf420
    static int32 lGetBoundaries(lua_State * L);
    // XP2 declaration 0x2ccf490
    static int32 lGetCentroid(lua_State * L);
    // XP2 declaration 0x2ccf4e0
    static int32 lGetName(lua_State * L);
    // XP2 declaration 0x2ccf570
    static int32 lSetName(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IMapTerritory::GetTypeName() { return "Territory"; }
}
