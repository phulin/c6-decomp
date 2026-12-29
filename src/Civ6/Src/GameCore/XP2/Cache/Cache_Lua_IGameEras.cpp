#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameEras.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerChoices1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerScores1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerThresholds1.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameEras.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278c580
void IGameEras::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCurrentEra, 0, "lGetCurrentEra", 0);
    lua_setfield(L, t, "GetCurrentEra");
    hks_pushnamedcclosure(L, lGetCurrentEraStartTurn, 0, "lGetCurrentEraStartTurn", 0);
    lua_setfield(L, t, "GetCurrentEraStartTurn");
    hks_pushnamedcclosure(L, lGetCurrentEraMinimumEndTurn, 0, "lGetCurrentEraMinimumEndTurn", 0);
    lua_setfield(L, t, "GetCurrentEraMinimumEndTurn");
    hks_pushnamedcclosure(L, lGetCurrentEraMaximumEndTurn, 0, "lGetCurrentEraMaximumEndTurn", 0);
    lua_setfield(L, t, "GetCurrentEraMaximumEndTurn");
    hks_pushnamedcclosure(L, lGetCurrentEraNumPlayersMoreAdvanced, 0, "lGetCurrentEraNumPlayersMoreAdvanced", 0);
    lua_setfield(L, t, "GetCurrentEraNumPlayersMoreAdvanced");
    hks_pushnamedcclosure(L, lGetCurrentEraNumPlayersAsOrLessAdvanced, 0, "lGetCurrentEraNumPlayersAsOrLessAdvanced", 0);
    lua_setfield(L, t, "GetCurrentEraNumPlayersAsOrLessAdvanced");
    hks_pushnamedcclosure(L, lGetNextEraCountdown, 0, "lGetNextEraCountdown", 0);
    lua_setfield(L, t, "GetNextEraCountdown");
    hks_pushnamedcclosure(L, lHasGoldenAge, 0, "lHasGoldenAge", 0);
    lua_setfield(L, t, "HasGoldenAge");
    hks_pushnamedcclosure(L, lHasHeroicGoldenAge, 0, "lHasHeroicGoldenAge", 0);
    lua_setfield(L, t, "HasHeroicGoldenAge");
    hks_pushnamedcclosure(L, lHasDarkAge, 0, "lHasDarkAge", 0);
    lua_setfield(L, t, "HasDarkAge");
    hks_pushnamedcclosure(L, lGetPlayerCurrentScore, 0, "lGetPlayerCurrentScore", 0);
    lua_setfield(L, t, "GetPlayerCurrentScore");
    hks_pushnamedcclosure(L, lGetPlayerPreviousScore, 0, "lGetPlayerPreviousScore", 0);
    lua_setfield(L, t, "GetPlayerPreviousScore");
    hks_pushnamedcclosure(L, lGetPlayerCurrentEraScoreBreakdown, 0, "lGetPlayerCurrentEraScoreBreakdown", 0);
    lua_setfield(L, t, "GetPlayerCurrentEraScoreBreakdown");
    hks_pushnamedcclosure(L, lGetPlayerPreviousEraScoreBreakdown, 0, "lGetPlayerPreviousEraScoreBreakdown", 0);
    lua_setfield(L, t, "GetPlayerPreviousEraScoreBreakdown");
    hks_pushnamedcclosure(L, lGetPlayerCommemorateChoices, 0, "lGetPlayerCommemorateChoices", 0);
    lua_setfield(L, t, "GetPlayerCommemorateChoices");
    hks_pushnamedcclosure(L, lGetPlayerComplimentChoices, 0, "lGetPlayerComplimentChoices", 0);
    lua_setfield(L, t, "GetPlayerComplimentChoices");
    hks_pushnamedcclosure(L, lGetPlayerActiveCommemorations, 0, "lGetPlayerActiveCommemorations", 0);
    lua_setfield(L, t, "GetPlayerActiveCommemorations");
    hks_pushnamedcclosure(L, lGetPlayerNumAllowedCommemorations, 0, "lGetPlayerNumAllowedCommemorations", 0);
    lua_setfield(L, t, "GetPlayerNumAllowedCommemorations");
    hks_pushnamedcclosure(L, lGetPlayerGoldenAgeThreshold, 0, "lGetPlayerGoldenAgeThreshold", 0);
    lua_setfield(L, t, "GetPlayerGoldenAgeThreshold");
    hks_pushnamedcclosure(L, lGetPlayerDarkAgeThreshold, 0, "lGetPlayerDarkAgeThreshold", 0);
    lua_setfield(L, t, "GetPlayerDarkAgeThreshold");
    hks_pushnamedcclosure(L, lGetPlayerThresholdBaseline, 0, "lGetPlayerThresholdBaseline", 0);
    lua_setfield(L, t, "GetPlayerThresholdBaseline");
    hks_pushnamedcclosure(L, lGetPlayerGoldenAgeThresholdBreakdown, 0, "lGetPlayerGoldenAgeThresholdBreakdown", 0);
    lua_setfield(L, t, "GetPlayerGoldenAgeThresholdBreakdown");
    hks_pushnamedcclosure(L, lGetPlayerDarkAgeThresholdBreakdown, 0, "lGetPlayerDarkAgeThresholdBreakdown", 0);
    lua_setfield(L, t, "GetPlayerDarkAgeThresholdBreakdown");
    hks_pushnamedcclosure(L, lGetPlayerPreviousGoldenAgeThreshold, 0, "lGetPlayerPreviousGoldenAgeThreshold", 0);
    lua_setfield(L, t, "GetPlayerPreviousGoldenAgeThreshold");
    hks_pushnamedcclosure(L, lGetPlayerPreviousDarkAgeThreshold, 0, "lGetPlayerPreviousDarkAgeThreshold", 0);
    lua_setfield(L, t, "GetPlayerPreviousDarkAgeThreshold");
    hks_pushnamedcclosure(L, lIsPlayerAlwaysAllowedCommemorationQuest, 0, "lIsPlayerAlwaysAllowedCommemorationQuest", 0);
    lua_setfield(L, t, "IsPlayerAlwaysAllowedCommemorationQuest");
    hks_pushnamedcclosure(L, lGetFinalEra, 0, "lGetFinalEra", 0);
    lua_setfield(L, t, "GetFinalEra");
}

// Linux XP2 RVA 0x278d230
int32 IGameEras::lGetPlayerActiveCommemorations(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vector;
    instance->GetPlayerActiveCommemorations(static_cast<GameCore::PlayerTypes>(value), vector);
    const auto size2 = vector.size();
    lua_createtable(L, size2, 0);
    if (size2 > 0) {
        int i2 = 1;
        for (auto& value : vector) {
            lua_pushinteger(L, static_cast<int>(value));
            lua_rawseti(L, -2, i2);
            ++i2;
        }
        return 1;
    }
    return 1;
}

// Linux XP2 RVA 0x278d050
int32 IGameEras::lGetPlayerCommemorateChoices(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vector;
    instance->GetPlayerCommemorateChoices(static_cast<GameCore::PlayerTypes>(value), vector);
    const auto size2 = vector.size();
    lua_createtable(L, size2, 0);
    if (size2 > 0) {
        int i2 = 1;
        for (auto& value : vector) {
            lua_pushinteger(L, static_cast<int>(value));
            lua_rawseti(L, -2, i2);
            ++i2;
        }
        return 1;
    }
    return 1;
}

// Linux XP2 RVA 0x278d140
int32 IGameEras::lGetPlayerComplimentChoices(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    eastl::vector<int, eastl::allocator> vector;
    instance->GetPlayerComplimentChoices(static_cast<GameCore::PlayerTypes>(value), vector);
    const auto size2 = vector.size();
    lua_createtable(L, size2, 0);
    if (size2 > 0) {
        int i2 = 1;
        for (auto& value : vector) {
            lua_pushinteger(L, value);
            lua_rawseti(L, -2, i2);
            ++i2;
        }
        return 1;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
namespace GameCore::Cache::Lua {

using EraScore = GameCore::Game::Eras::EraScoreTypes;
using ThresholdShift = GameCore::Game::Eras::ThresholdShiftTypes;

::String::Basic IGameEras::GetTextForEraScoreType(Game::Eras* eras, EraScore type, PlayerTypes player, bool previous) {
    auto text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_UNKNOWN_SOURCE");
    switch (type) {
    case EraScore::PRIDE_MOMENT:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_PRIDE_MOMENTS");
        break;
    case EraScore::TECH_BOOST:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_TECH_BOOSTS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerTechBoost(player)
                          : eras->GetPlayerCurrentEraScorePerTechBoost(player));
        break;
    case EraScore::CIVIC_BOOST:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CIVIC_BOOSTS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerCivicBoost(player)
                          : eras->GetPlayerCurrentEraScorePerCivicBoost(player));
        break;
    case EraScore::CITY_RELIGION_CONVERSIONS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CITY_RELIGION_CONVERSIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerCityReligionConversion(player)
                          : eras->GetPlayerCurrentEraScorePerCityReligionConversion(player));
        break;
    case EraScore::DISTRICT_CONSTRUCTIONS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_DISTRICT_CONSTRUCTIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerDistrictConstructed(player)
                          : eras->GetPlayerCurrentEraScorePerDistrictConstructed(player));
        break;
    case EraScore::CORPS_KILLED:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CORPS_KILLS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerCorpsKilled(player)
                          : eras->GetPlayerCurrentEraScorePerCorpsKilled(player));
        break;
    case EraScore::ARMY_KILLED:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_ARMY_KILLS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerArmyKilled(player)
                          : eras->GetPlayerCurrentEraScorePerArmyKilled(player));
        break;
    case EraScore::TRADE_ROUTE_COMPLETIONS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_TRADE_ROUTE_COMPLETIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerTradeRouteCompleted(player)
                          : eras->GetPlayerCurrentEraScorePerTradeRouteCompleted(player));
        break;
    case EraScore::MAP_DISCOVERIES:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_MAP_DISCOVERIES");
        text << (previous ? eras->GetPlayerPreviousEraScorePerContinentDiscovered(player)
                          : eras->GetPlayerCurrentEraScorePerContinentDiscovered(player));
        text << (previous ? eras->GetPlayerPreviousEraScorePerNaturalWonderDiscovered(player)
                          : eras->GetPlayerCurrentEraScorePerNaturalWonderDiscovered(player));
        break;
    case EraScore::NON_BARBARIAN_UNIT_SEA_KILLS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_NON_BARBARIAN_UNIT_SEA_KILLS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerNonBarbarianUnitSeaKilled(player)
                          : eras->GetPlayerCurrentEraScorePerNonBarbarianUnitSeaKilled(player));
        break;
    case EraScore::SCIENCE_BUILDING_CONSTRUCTIONS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_SCIENCE_BUILDING_CONSTRUCTIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerScienceBuildingConstructed(player)
                          : eras->GetPlayerCurrentEraScorePerScienceBuildingConstructed(player));
        break;
    case EraScore::CULTURE_BUILDING_CONSTRUCTIONS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CULTURE_BUILDING_CONSTRUCTIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerCultureBuildingConstructed(player)
                          : eras->GetPlayerCurrentEraScorePerCultureBuildingConstructed(player));
        break;
    case EraScore::AERODROME_BUILDING_CONSTRUCTIONS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_AERODROME_BUILDING_CONSTRUCTIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerAerodromeBuildingConstructed(player)
                          : eras->GetPlayerCurrentEraScorePerAerodromeBuildingConstructed(player));
        break;
    case EraScore::INDUSTRIAL_BUILDING_CONSTRUCTIONS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_INDUSTRIAL_BUILDING_CONSTRUCTIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerIndustrialBuildingConstructed(player)
                          : eras->GetPlayerCurrentEraScorePerIndustrialBuildingConstructed(player));
        break;
    case EraScore::SPY_SUCCESSFUL_MISSIONS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_SPY_MISSIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerSpySuccessfulMission(player)
                          : eras->GetPlayerCurrentEraScorePerSpySuccessfulMission(player));
        break;
    case EraScore::ARTIFACT_EXTRACTIONS:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_ARTIFACT_EXTRACTIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerArtifactExtracted(player)
                          : eras->GetPlayerCurrentEraScorePerArtifactExtracted(player));
        break;
    case EraScore::GREAT_PEOPLE_EARNED:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_GREAT_PEOPLE_EARNED");
        text << (previous ? eras->GetPlayerPreviousEraScorePerGreatPersonEarned(player)
                          : eras->GetPlayerCurrentEraScorePerGreatPersonEarned(player));
        break;
    case EraScore::CURRENT_TECH:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CURRENT_TECH_COMPLETIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerCurrentTech(player)
                          : eras->GetPlayerCurrentEraScorePerCurrentTech(player));
        break;
    case EraScore::CURRENT_CIVIC:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CURRENT_CIVIC_COMPLETIONS");
        text << (previous ? eras->GetPlayerPreviousEraScorePerCurrentCivic(player)
                          : eras->GetPlayerCurrentEraScorePerCurrentCivic(player));
        break;
    case EraScore::NON_BARBARIAN_UNITS_KILLED_BY_GDR:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_NON_BARBARIAN_UNITS_KILLED_BY_GDR");
        text << (previous ? eras->GetPlayerPreviousEraScorePerNonBarbarianUnitKilledByGDR(player)
                          : eras->GetPlayerCurrentEraScorePerNonBarbarianUnitKilledByGDR(player));
        break;
    case EraScore::UNIT_PROMOTIONS_EARNED:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_UNIT_PROMOTIONS_EARNED");
        text << (previous ? eras->GetPlayerPreviousEraScorePerUnitPromotionEarned(player)
                          : eras->GetPlayerCurrentEraScorePerUnitPromotionEarned(player));
        break;
    default:
        break;
    }
    return text.toUTF8();
}

::String::Basic IGameEras::GetTextForThresholdShiftType(Game::Eras* eras, ThresholdShift type, PlayerTypes, bool) {
    auto text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_UNKNOWN_SOURCE");
    switch (type) {
    case ThresholdShift::CITIES:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_CITIES");
        text << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_CITY();
        break;
    case ThresholdShift::UNHAPPY_CITIES:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_UNHAPPY_CITIES");
        text << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_MISSING_AMENITY();
        break;
    case ThresholdShift::GOVERNMENT:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_GOVERNMENT");
        break;
    case ThresholdShift::INCOMPLETE_TECH:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_TECH");
        break;
    case ThresholdShift::INCOMPLETE_CIVIC:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_CIVIC");
        break;
    case ThresholdShift::INCOMPLETE_OLD_TECH:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_OLD_TECH");
        break;
    case ThresholdShift::INCOMPLETE_OLD_CIVIC:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_OLD_CIVIC");
        break;
    case ThresholdShift::PAST_GOLDEN_AGES:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_PAST_GOLDEN_AGES");
        text << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE();
        break;
    case ThresholdShift::PAST_DARK_AGES:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_PAST_DARK_AGES");
        text << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_PAST_DARK_AGE();
        break;
    case ThresholdShift::ANARCHY:
        text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_ANARCHY");
        text << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_ANARCHY();
        break;
    case ThresholdShift::ERA_DEFINED:
        if (const auto* era = Definitions::GetEraDefinitions().Find(static_cast<uint>(eras->GetCurrentEra()))) {
            text = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_ERA_DEFINED");
            text << era->GetName();
        }
        break;
    default:
        break;
    }
    return text.toUTF8();
}

static void AddEraRow(lua_State* L, ::Lua::Table& table, int index, const char* name, int value) {
    auto row = ::Lua::Table::Create(L, 0, 1);
    row[name] = value;
    table.SetField<::Lua::Table>(index, row);
}

template<class Label>
static int PushEraBreakdown(lua_State* L, const eastl::vector<int, eastl::allocator>& values, Label label,
                            const char* base = nullptr, int amount = 0) {
    int count = base ? 1 : 0;
    for (int value : values) count += (value != 0);
    auto rows = ::Lua::Table::Create(L, count, 0);
    int next = 1;
    if (base) AddEraRow(L, rows, next++, base, amount);
    for (uint i = 0; i < values.size(); ++i) {
        if (values[i]) AddEraRow(L, rows, next++, label(i).c_str(), values[i]);
    }
    rows.Push();
    return 1;
}

int32 IGameEras::lGetPlayerCurrentEraScoreBreakdown(lua_State* L) {
    auto* eras = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    eastl::vector<int, eastl::allocator> scores, prior;
    eras->GetPlayerCurrentEraScores(player, scores);
    eras->GetPlayerPreviousEraScores(player, prior);
    for (uint i = 0; i < scores.size() && i < prior.size(); ++i) scores[i] -= prior[i];
    return PushEraBreakdown(L, scores, [=](uint i) {
        return GetTextForEraScoreType(eras, static_cast<EraScore>(i), player, false);
    });
}

int32 IGameEras::lGetPlayerPreviousEraScoreBreakdown(lua_State* L) {
    auto* eras = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    eastl::vector<int, eastl::allocator> scores, prior;
    eras->GetPlayerPreviousEraScores(player, scores);
    eras->GetPlayerPreviousPreviousEraScores(player, prior);
    for (uint i = 0; i < scores.size() && i < prior.size(); ++i) scores[i] -= prior[i];
    return PushEraBreakdown(L, scores, [=](uint i) {
        return GetTextForEraScoreType(eras, static_cast<EraScore>(i), player, true);
    });
}

int32 IGameEras::lGetPlayerDarkAgeThresholdBreakdown(lua_State* L) {
    auto* eras = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    eastl::vector<int, eastl::allocator> shifts;
    eras->GetPlayerThresholdShifts(player, shifts);
    auto name = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_BASE_DARK_AGE");
    const int base = eras->GetPlayerDarkAgeBaseThreshold(player) - eras->GetPlayerThresholdBaseline(player);
    return PushEraBreakdown(L, shifts, [=](uint i) {
        return GetTextForThresholdShiftType(eras, static_cast<ThresholdShift>(i), player, false);
    }, name.toUTF8(), base);
}

int32 IGameEras::lGetPlayerGoldenAgeThresholdBreakdown(lua_State* L) {
    auto* eras = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    eastl::vector<int, eastl::allocator> shifts;
    eras->GetPlayerThresholdShifts(player, shifts);
    auto name = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_BASE_GOLDEN_AGE");
    const int base = eras->GetPlayerGoldenAgeBaseThreshold(player) - eras->GetPlayerThresholdBaseline(player);
    return PushEraBreakdown(L, shifts, [=](uint i) {
        return GetTextForThresholdShiftType(eras, static_cast<ThresholdShift>(i), player, false);
    }, name.toUTF8(), base);
}

} // namespace GameCore::Cache::Lua
#endif

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278dae0
void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
