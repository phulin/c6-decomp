#include "GameCore/Cache/Lua/IAiCityBuild.hpp"
#include "Platform/Memory.hpp"
#include <algorithm>
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "Types/Vector.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276d120
void IAiCityBuild::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276dc50
const char * IAiCityBuild::GetTypeName() { return "CacheAiCityBuild"; }

// Linux XP2 RVA 0x276d0b0
void IAiCityBuild::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiCityBuild.cpp",
            27, 51, 0) IAiCityBuild());
    }
}

// Linux XP2 RVA 0x276d130
void IAiCityBuild::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetImprovementRecommendations, 0, "lGetImprovementRecommendations", 0);
    lua_setfield(L, t, "GetImprovementRecommendations");
    hks_pushnamedcclosure(L, lGetImprovementRecommendationsForBuilder, 0, "lGetImprovementRecommendationsForBuilder", 0);
    lua_setfield(L, t, "GetImprovementRecommendationsForBuilder");
    hks_pushnamedcclosure(L, lGetBuildRecommendations, 0, "lGetBuildRecommendations", 0);
    lua_setfield(L, t, "GetBuildRecommendations");
}

// Linux XP2 RVA 0x276d1d0
int32 IAiCityBuild::lGetImprovementRecommendations(lua_State* L) {
    GetInstance(L, 1, true);
    return 1;
}

// Linux XP2 RVA 0x276d1f0
int32 IAiCityBuild::lGetImprovementRecommendationsForBuilder(lua_State* L) {
    auto* ai = GetInstance(L, 1, true);
    const auto* unit = ::GameCore::Lua::Utility::GetUnitInstance(L, 2);
    if (ai && unit) {
        const uint type = unit->GetDefinition()->GetUnitTypeHash();
        const auto& units = ai->GetBuildUnits();
        const auto& indices = ai->GetBuilderIndices();
        const auto& scores = ai->GetRecommendedImprovementScores();
        const auto& improvements = ai->GetRecommendedImprovements();
        const auto& spots = ai->GetRecommendedImprovementSpots();
        const auto found = std::find(units.begin(), units.end(), type);
        if (found != units.end()) {
            const int index = found - units.begin();
            const int first = indices[index];
            const int last = static_cast<int>(indices.size()) > index + 1 ? indices[index + 1] : static_cast<int>(spots.size());
            if (last - first > 0) {
                lua_createtable(L, last - first, 0);
                int row = 1;
                for (int i = first; i < last; ++i) {
                    lua_createtable(L, 0, 3);
                    lua_pushinteger(L, spots[i]);
                    lua_setfield(L, -2, "ImprovementLocation");
                    lua_pushinteger(L, improvements[i]);
                    lua_setfield(L, -2, "ImprovementHash");
                    lua_pushinteger(L, scores[i]);
                    lua_setfield(L, -2, "ImprovementScore");
                    lua_rawseti(L, -2, row++);
                }
                return 1;
            }
        }
        lua_createtable(L, 0, 0);
    }
    return 1;
}

// Linux XP2 RVA 0x276d420
int32 IAiCityBuild::lGetBuildRecommendations(lua_State* L) {
    if (auto* ai = GetInstance(L, 1, true)) {
        const auto& scores = ai->GetBuildRecommendationScores();
        const auto& items = ai->GetBuildRecommendations();
        lua_createtable(L, scores.size(), 0);
        for (uint i = 0; i < scores.size();) {
            lua_createtable(L, 0, 2);
            lua_pushinteger(L, items[i]);
            lua_setfield(L, -2, "BuildItemHash");
            lua_pushinteger(L, scores[i++]);
            lua_setfield(L, -2, "BuildItemScore");
            lua_rawseti(L, -2, i);
        }
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
