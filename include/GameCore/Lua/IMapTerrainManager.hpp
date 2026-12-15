#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapTerrainManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager> {
public:
    static void RegisterMembers(lua_State * L);
protected:
    static int32_t lIsFlooded(lua_State* L);
    static int32_t lIsSubmerged(lua_State* L);
    static int32_t lIsProtected(lua_State* L);
    static int32_t lGetCoastalLowlandType(lua_State* L);
    static int32_t lFloodCoast(lua_State* L);
    static int32_t lSubmergeCoast(lua_State* L);
    static int32_t lClearCoastalFlooding(lua_State* L);
public:
    static const char* GetInstanceName();
};

} // namespace GameCore::Lua
