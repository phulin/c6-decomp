#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IAiGrandStrategic
namespace GameCore::Cache::Lua {
class IAiGrandStrategic : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic> {
public:
    // XP2 declaration 0x276edd0
    IAiGrandStrategic();
    // XP2 declaration 0x276e7e0
    static void Register(lua_State * L);
    // XP2 declaration 0x276e860
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x276e850
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x276efd0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x276e900
    static int32 lGetSettlementRecommendations(lua_State * L);
    // XP2 declaration 0x276ebd0
    static int32 lGetCivicsRecommendations(lua_State * L);
    // XP2 declaration 0x276ecd0
    static int32 lGetTechRecommendations(lua_State * L);
};
}
#endif // XP2 scaffold
