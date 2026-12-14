#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IAiDiplomacy : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic">> {
public:
    // XP2 declaration 0x276dfd0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e040
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e050
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x276e1f0
    // DWARF: static int32 lGetDiplomaticModifiers(lua_State * L);
    static int32_t lGetDiplomaticModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e330
    // DWARF: static int32 lGetDealItemDesirability(lua_State * L);
    static int32_t lGetDealItemDesirability(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e340
    // DWARF: static int32 lGetDealItemDesirabilityString(lua_State * L);
    static int32_t lGetDealItemDesirabilityString(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276e350
    IAiDiplomacy();
protected:
    // XP2 declaration 0x276e370
    // DWARF: static int32 lGetDiplomaticScore(lua_State * L);
    static int32_t lGetDiplomaticScore(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e380
    // DWARF: static int32 lGetDiplomaticStateIndex(lua_State * L);
    static int32_t lGetDiplomaticStateIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e390
    // DWARF: static int32 lGetThreatFrom(lua_State * L);
    static int32_t lGetThreatFrom(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e3a0
    // DWARF: static int32 lGetTrustFrom(lua_State * L);
    static int32_t lGetTrustFrom(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e3b0
    // DWARF: static int32 lGetThreatString(lua_State * L);
    static int32_t lGetThreatString(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e3c0
    // DWARF: static int32 lGetTrustString(lua_State * L);
    static int32_t lGetTrustString(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276e7d0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
