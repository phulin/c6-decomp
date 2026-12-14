#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IWorldBuilderUnitManager : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager">> {
public:
    // XP2 declaration 0x2d42210
    static const char * GetTypeName();
    // XP2 declaration 0x2d47db0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2d47e70
    // DWARF: static int32 lCreate(lua_State * L);
    static int32_t lCreate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d47f60
    // DWARF: static int32 lRemove(lua_State * L);
    static int32_t lRemove(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d47fd0
    // DWARF: static int32 lRemoveAt(lua_State * L);
    static int32_t lRemoveAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2d480f0
    // DWARF: static int32 lRemoveAll(lua_State * L);
    static int32_t lRemoveAll(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2d48140
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
