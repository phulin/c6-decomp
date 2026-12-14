#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapFeature : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance">> {
public:
    // XP2 declaration 0x2cc5c80
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cc5d10
    // DWARF: static int32 lGetType(lua_State * L);
    static int32_t lGetType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5d60
    // DWARF: static int32 lGetDirection(lua_State * L);
    static int32_t lGetDirection(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5db0
    // DWARF: static int32 lGetPlots(lua_State * L);
    static int32_t lGetPlots(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cc5ec0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc5fc0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
