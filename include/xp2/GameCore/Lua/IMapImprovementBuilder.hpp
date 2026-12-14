#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapImprovementBuilder : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder">> {
public:
    // XP2 declaration 0x2cc6a00
    // DWARF: static GameCore::Map::Improvement::Builder * GetInstance(lua_State *, int);
    static GameCore::Map::Improvement::Builder * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cc6a10
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cc6a60
    // DWARF: static int32 lSetImprovementType(lua_State * L);
    static int32_t lSetImprovementType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6ad0
    // DWARF: static int32 lSetImprovementPillaged(lua_State * L);
    static int32_t lSetImprovementPillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc6b30
    // DWARF: static int32 lCanHaveImprovement(lua_State * L);
    static int32_t lCanHaveImprovement(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9160
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
