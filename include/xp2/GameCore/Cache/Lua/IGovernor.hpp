#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGovernor : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance">> {
public:
    // XP2 declaration 0x2796f20
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2796f90
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2796fa0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27971f0
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797230
    // DWARF: static int32 lGetAssignedCity(lua_State * L);
    static int32_t lGetAssignedCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797260
    // DWARF: static int32 lHasPromotion(lua_State * L);
    static int32_t lHasPromotion(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27972c0
    IGovernor();
protected:
    // XP2 declaration 0x27972e0
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27972f0
    // DWARF: static int32 lGetOwner(lua_State * L);
    static int32_t lGetOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797300
    // DWARF: static int32 lGetName(lua_State * L);
    static int32_t lGetName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797310
    // DWARF: static int32 lGetType(lua_State * L);
    static int32_t lGetType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797320
    // DWARF: static int32 lGetTurnsOnSite(lua_State * L);
    static int32_t lGetTurnsOnSite(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797330
    // DWARF: static int32 lGetIdentityPressure(lua_State * L);
    static int32_t lGetIdentityPressure(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797340
    // DWARF: static int32 lIsEstablished(lua_State * L);
    static int32_t lIsEstablished(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797350
    // DWARF: static int32 lIsGovernCityState(lua_State * L);
    static int32_t lIsGovernCityState(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797360
    // DWARF: static int32 lGetTurnsToEstablish(lua_State * L);
    static int32_t lGetTurnsToEstablish(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797370
    // DWARF: static int32 lGetNeutralizedTurns(lua_State * L);
    static int32_t lGetNeutralizedTurns(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27976e0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
