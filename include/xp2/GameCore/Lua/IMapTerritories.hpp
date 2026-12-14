#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapTerritories : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container">> {
public:
    // XP2 declaration 0x2cceac0
    // DWARF: static GameCore::Map::Territory::Container * GetInstance(lua_State *, int);
    static GameCore::Map::Territory::Container * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2ccead0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cceb40
    // DWARF: static int32 lMembers(lua_State * L);
    static int32_t lMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cceb60
    // DWARF: static int32 lMembersAux(lua_State * L);
    static int32_t lMembersAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccebf0
    // DWARF: static int32 lGetTerritory(lua_State * L);
    static int32_t lGetTerritory(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ccec40
    // DWARF: static int32 lGetTerritoryAt(lua_State * L);
    static int32_t lGetTerritoryAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cceca0
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9e50
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
