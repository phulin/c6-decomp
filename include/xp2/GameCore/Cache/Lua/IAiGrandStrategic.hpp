#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IAiGrandStrategic : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic">> {
public:
    // XP2 declaration 0x276e7e0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e850
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276e860
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x276e900
    // DWARF: static int32 lGetSettlementRecommendations(lua_State * L);
    static int32_t lGetSettlementRecommendations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276ebd0
    // DWARF: static int32 lGetCivicsRecommendations(lua_State * L);
    static int32_t lGetCivicsRecommendations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x276ecd0
    // DWARF: static int32 lGetTechRecommendations(lua_State * L);
    static int32_t lGetTechRecommendations(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276edd0
    IAiGrandStrategic();
    // XP2 declaration 0x276efd0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
