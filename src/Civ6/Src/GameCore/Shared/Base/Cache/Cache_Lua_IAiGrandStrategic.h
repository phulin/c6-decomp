#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::AI { class GrandStrategic; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IAiGrandStrategic : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic> {
public:
    // XP2 declaration 0x276e7e0
    static void Register(lua_State * L);
    // XP2 declaration 0x276e860
    virtual void PushMethods(lua_State * L, int t);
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

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Cache::Lua {
inline const char * IAiGrandStrategic::GetTypeName() { return "CacheAiGrandStrategic"; }
}
