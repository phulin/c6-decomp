#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapTerrainManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager">> {
public:
    // XP2 declaration 0x2cce6f0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cce7b0
    // DWARF: static int32 lIsFlooded(lua_State * L);
    static int32_t lIsFlooded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce810
    // DWARF: static int32 lIsSubmerged(lua_State * L);
    static int32_t lIsSubmerged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce870
    // DWARF: static int32 lIsProtected(lua_State * L);
    static int32_t lIsProtected(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce8d0
    // DWARF: static int32 lGetCoastalLowlandType(lua_State * L);
    static int32_t lGetCoastalLowlandType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce920
    // DWARF: static int32 lFloodCoast(lua_State * L);
    static int32_t lFloodCoast(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce960
    // DWARF: static int32 lSubmergeCoast(lua_State * L);
    static int32_t lSubmergeCoast(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cce9a0
    // DWARF: static int32 lClearCoastalFlooding(lua_State * L);
    static int32_t lClearCoastalFlooding(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9bd0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
