#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IAiDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic> {
public:
    // XP2 declaration 0x276dfd0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x276e040
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x276e050
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x276e1f0
    static int32_t lGetDiplomaticModifiers(lua_State * L);
    // XP2 declaration 0x276e330
    static int32_t lGetDealItemDesirability(lua_State * L);
    // XP2 declaration 0x276e340
    static int32_t lGetDealItemDesirabilityString(lua_State * L);
public:
    // XP2 declaration 0x276e350
    IAiDiplomacy();
protected:
    // XP2 declaration 0x276e370
    static int32_t lGetDiplomaticScore(lua_State * L);
    // XP2 declaration 0x276e380
    static int32_t lGetDiplomaticStateIndex(lua_State * L);
    // XP2 declaration 0x276e390
    static int32_t lGetThreatFrom(lua_State * L);
    // XP2 declaration 0x276e3a0
    static int32_t lGetTrustFrom(lua_State * L);
    // XP2 declaration 0x276e3b0
    static int32_t lGetThreatString(lua_State * L);
    // XP2 declaration 0x276e3c0
    static int32_t lGetTrustString(lua_State * L);
public:
    // Linux XP2 RVA 0x276e7d0
    static const char* GetTypeName() { return "CacheAiDiplomacy"; }
};

} // namespace GameCore::Cache::Lua
