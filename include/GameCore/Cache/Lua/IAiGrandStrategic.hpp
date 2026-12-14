#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IAiGrandStrategic : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic> {
public:
    // XP2 declaration 0x276e7e0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x276e850
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x276e860
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x276e900
    static int32_t lGetSettlementRecommendations(lua_State * L);
    // XP2 declaration 0x276ebd0
    static int32_t lGetCivicsRecommendations(lua_State * L);
    // XP2 declaration 0x276ecd0
    static int32_t lGetTechRecommendations(lua_State * L);
public:
    // XP2 declaration 0x276edd0
    IAiGrandStrategic();
    // Linux XP2 RVA 0x276efd0
    static const char* GetTypeName() { return "CacheAiGrandStrategic"; }
};

} // namespace GameCore::Cache::Lua
