#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerVisibility : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference">> {
public:
    // XP2 declaration 0x27a9fa0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27aa020
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27aa0e0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27aa1d0
    // DWARF: static int32 lIsRevealed(lua_State * L);
    static int32_t lIsRevealed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aa260
    // DWARF: static int32 lIsVisible(lua_State * L);
    static int32_t lIsVisible(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aa2f0
    // DWARF: static int32 lIsUnitVisible(lua_State * L);
    static int32_t lIsUnitVisible(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aa350
    // DWARF: static int32 lGetState(lua_State * L);
    static int32_t lGetState(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aa3e0
    // DWARF: static int32 lGetLayerValue(lua_State * L);
    static int32_t lGetLayerValue(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27aa470
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aa4c0
    IPlayerVisibility();
    // XP2 declaration 0x27aa910
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
