#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IMapTerritory : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance> {
public:
    // Linux XP2 RVA 0x2ccef80
    static const char* GetTypeName() { return "Territory"; }
    // XP2 declaration 0x2ccef90
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ccf220
    static int32_t lIsNone(lua_State * L);
    // XP2 declaration 0x2ccf250
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2ccf280
    static int32_t lGetTerrainClass(lua_State * L);
    // XP2 declaration 0x2ccf2b0
    static int32_t lGetPlotCount(lua_State * L);
    // XP2 declaration 0x2ccf2e0
    static int32_t lGetFeatureCount(lua_State * L);
    // XP2 declaration 0x2ccf330
    static int32_t lGetTotalFeatures(lua_State * L);
    // XP2 declaration 0x2ccf360
    static int32_t lGetRiverEdgeCount(lua_State * L);
    // XP2 declaration 0x2ccf390
    static int32_t lGetTotalNaturalWonders(lua_State * L);
    // XP2 declaration 0x2ccf3c0
    static int32_t lIsLake(lua_State * L);
    // XP2 declaration 0x2ccf3f0
    static int32_t lIsSea(lua_State * L);
    // XP2 declaration 0x2ccf420
    static int32_t lGetBoundaries(lua_State * L);
    // XP2 declaration 0x2ccf490
    static int32_t lGetCentroid(lua_State * L);
    // XP2 declaration 0x2ccf4e0
    static int32_t lGetName(lua_State * L);
    // XP2 declaration 0x2ccf570
    static int32_t lSetName(lua_State * L);
public:
    // Linux XP2 RVA 0x2ccf5f0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
