#include "GameCore/Cache/Lua/IAiGrandStrategic.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IAiGrandStrategic.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276e850
void IAiGrandStrategic::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276efd0
const char * IAiGrandStrategic::GetTypeName() { return "CacheAiGrandStrategic"; }

// Linux XP2 RVA 0x276e7e0
void IAiGrandStrategic::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiGrandStrategic.cpp",
            21, 51, 0) IAiGrandStrategic());
    }
}

// Linux XP2 RVA 0x276e860
void IAiGrandStrategic::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetSettlementRecommendations, 0, "lGetSettlementRecommendations", 0);
    lua_setfield(L, t, "GetSettlementRecommendations");
    hks_pushnamedcclosure(L, lGetCivicsRecommendations, 0, "lGetCivicsRecommendations", 0);
    lua_setfield(L, t, "GetCivicsRecommendations");
    hks_pushnamedcclosure(L, lGetTechRecommendations, 0, "lGetTechRecommendations", 0);
    lua_setfield(L, t, "GetTechRecommendations");
}

} // namespace GameCore::Cache::Lua
