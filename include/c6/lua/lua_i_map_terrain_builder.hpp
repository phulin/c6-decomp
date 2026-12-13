#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IMapTerrainBuilder
namespace GameCore::Lua {
class IMapTerrainBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder> {
public:
    // XP2 declaration 0x2ce92e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccd720
    static GameCore::Map::Terrain::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccd730
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccde10
    static int32 lGetInlandCorner(lua_State * L);
    // XP2 declaration 0x2cce190
    static int32 lSetNEOfCliff(lua_State * L);
    // XP2 declaration 0x2cce1e0
    static int32 lSetWOfCliff(lua_State * L);
    // XP2 declaration 0x2cce230
    static int32 lSetNWOfCliff(lua_State * L);
    // XP2 declaration 0x2cce280
    static int32 lSetContinentType(lua_State * L);
    // XP2 declaration 0x2cce320
    static int32 lGetFractalFlags(lua_State * L);
    // XP2 declaration 0x2cce3b0
    static int32 lAnalyzeChokepoints(lua_State * L);
    // XP2 declaration 0x2cce3d0
    static int32 lStampContinents(lua_State * L);
    // XP2 declaration 0x2cce3f0
    static int32 lAddCoastalLowland(lua_State * L);
    // XP2 declaration 0x2cce440
    static int32 lAddIce(lua_State * L);
    // XP2 declaration 0x2cce480
    static int32 lGenerateFloodplains(lua_State * L);
};
}
#endif // XP2 scaffold
