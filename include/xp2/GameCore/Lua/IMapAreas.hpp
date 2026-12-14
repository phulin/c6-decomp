#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapAreas : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapAreas, GameCore::Map::Area::Container">> {
public:
    // XP2 declaration 0x2cc5600
    // DWARF: static GameCore::Map::Area::Container * GetInstance(lua_State *, int);
    static GameCore::Map::Area::Container * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cc5620
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cc56b0
    // DWARF: static int32 lMembers(lua_State * L);
    static int32_t lMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc56d0
    // DWARF: static int32 lMembersAux(lua_State * L);
    static int32_t lMembersAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5770
    // DWARF: static int32 lGetArea(lua_State * L);
    static int32_t lGetArea(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc57d0
    // DWARF: static int32 lFindBiggestArea(lua_State * L);
    static int32_t lFindBiggestArea(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5830
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5860
    // DWARF: static int32 lGetLandCount(lua_State * L);
    static int32_t lGetLandCount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce90e0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
