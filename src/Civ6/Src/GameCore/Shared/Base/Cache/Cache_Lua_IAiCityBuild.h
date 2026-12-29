#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::AI { class CityBuild; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IAiCityBuild : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild> {
public:
    // XP2 declaration 0x276d0b0
    static void Register(lua_State * L);
    // XP2 declaration 0x276d130
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x276d120
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x276dc50
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x276d1d0
    static int32 lGetImprovementRecommendations(lua_State * L);
    // XP2 declaration 0x276d1f0
    static int32 lGetImprovementRecommendationsForBuilder(lua_State * L);
    // XP2 declaration 0x276d420
    static int32 lGetBuildRecommendations(lua_State * L);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * IAiCityBuild::GetTypeName() { return "CacheAiCityBuild"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IAiCityBuild::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
