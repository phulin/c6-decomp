#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapTerrainManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager> {
public:
    // XP2 declaration 0x2cce6f0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cce7b0
    static int32_t lIsFlooded(lua_State * L);
    // XP2 declaration 0x2cce810
    static int32_t lIsSubmerged(lua_State * L);
    // XP2 declaration 0x2cce870
    static int32_t lIsProtected(lua_State * L);
    // XP2 declaration 0x2cce8d0
    static int32_t lGetCoastalLowlandType(lua_State * L);
    // XP2 declaration 0x2cce920
    static int32_t lFloodCoast(lua_State * L);
    // XP2 declaration 0x2cce960
    static int32_t lSubmergeCoast(lua_State * L);
    // XP2 declaration 0x2cce9a0
    static int32_t lClearCoastalFlooding(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9bd0
    static const char* GetInstanceName() { return "TerrainManager"; }
};

} // namespace GameCore::Lua
