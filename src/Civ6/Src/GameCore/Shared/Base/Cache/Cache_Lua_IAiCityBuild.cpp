#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiCityBuild.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Cache::Lua {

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
            int last;
            if (static_cast<int>(indices.size()) <= index + 1) last = static_cast<int>(spots.size());
            else last = indices[index + 1];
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

// Linux XP2 RVA 0x276d120
void IAiCityBuild::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
