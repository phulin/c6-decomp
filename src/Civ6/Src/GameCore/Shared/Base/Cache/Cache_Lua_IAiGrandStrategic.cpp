#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiGrandStrategic.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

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

// Linux XP2 RVA 0x276ebd0
int32 IAiGrandStrategic::lGetCivicsRecommendations(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto& recommendedCivicScores = instance->GetRecommendedCivicScores();
    auto& recommendedCivics = instance->GetRecommendedCivics();
    lua_createtable(L, recommendedCivicScores.size(), 0);
    for (int i2 = 0; i2 < recommendedCivicScores.size(); ++i2) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, recommendedCivics[i2]);
        lua_setfield(L, -2, "CivicHash");
        lua_pushinteger(L, recommendedCivicScores[i2]);
        lua_setfield(L, -2, "CivicScore");
        lua_rawseti(L, -2, i2 + 1);
    }
    return 1;
}

// Linux XP2 RVA 0x276ecd0
int32 IAiGrandStrategic::lGetTechRecommendations(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto& recommendedTechScores = instance->GetRecommendedTechScores();
    auto& recommendedTechs = instance->GetRecommendedTechs();
    lua_createtable(L, recommendedTechScores.size(), 0);
    for (int i2 = 0; i2 < recommendedTechScores.size(); ++i2) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, recommendedTechs[i2]);
        lua_setfield(L, -2, "TechHash");
        lua_pushinteger(L, recommendedTechScores[i2]);
        lua_setfield(L, -2, "TechScore");
        lua_rawseti(L, -2, i2 + 1);
    }
    return 1;
}

// Linux XP2 RVA 0x276e850
void IAiGrandStrategic::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
