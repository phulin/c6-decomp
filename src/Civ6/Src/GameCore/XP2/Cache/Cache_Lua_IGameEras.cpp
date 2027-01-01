#include <EASTL/vector.h>
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameEras.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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
    const int size2 = static_cast<int>(vector.size());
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
    const int size2 = static_cast<int>(vector.size());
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
    const int size2 = static_cast<int>(vector.size());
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

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
namespace GameCore::Cache::Lua {

using EraScore = GameCore::Game::Eras::EraScoreTypes;
using ThresholdShift = GameCore::Game::Eras::ThresholdShiftTypes;

// Linux XP2 RVA 0x278daf0
::String::Basic IGameEras::GetTextForEraScoreType(Game::Eras* pkInstance, EraScore type, PlayerTypes ePlayer, bool bForPreviousEra) {
    Localization::String s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_UNKNOWN_SOURCE");
    if (pkInstance) {
        switch (type) {
        case EraScore::PRIDE_MOMENT:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_PRIDE_MOMENTS");
            break;
        case EraScore::TECH_BOOST:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_TECH_BOOSTS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerTechBoost(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerTechBoost(ePlayer));
            break;
        case EraScore::CIVIC_BOOST:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CIVIC_BOOSTS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerCivicBoost(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerCivicBoost(ePlayer));
            break;
        case EraScore::CITY_RELIGION_CONVERSIONS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CITY_RELIGION_CONVERSIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerCityReligionConversion(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerCityReligionConversion(ePlayer));
            break;
        case EraScore::DISTRICT_CONSTRUCTIONS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_DISTRICT_CONSTRUCTIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerDistrictConstructed(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerDistrictConstructed(ePlayer));
            break;
        case EraScore::CORPS_KILLED:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CORPS_KILLS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerCorpsKilled(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerCorpsKilled(ePlayer));
            break;
        case EraScore::ARMY_KILLED:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_ARMY_KILLS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerArmyKilled(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerArmyKilled(ePlayer));
            break;
        case EraScore::TRADE_ROUTE_COMPLETIONS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_TRADE_ROUTE_COMPLETIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerTradeRouteCompleted(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerTradeRouteCompleted(ePlayer));
            break;
        case EraScore::MAP_DISCOVERIES:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_MAP_DISCOVERIES");
            if (bForPreviousEra) {
                s << pkInstance->GetPlayerPreviousEraScorePerContinentDiscovered(ePlayer);
                s << pkInstance->GetPlayerPreviousEraScorePerNaturalWonderDiscovered(ePlayer);
            } else {
                s << pkInstance->GetPlayerCurrentEraScorePerContinentDiscovered(ePlayer);
                s << pkInstance->GetPlayerCurrentEraScorePerNaturalWonderDiscovered(ePlayer);
            }
            break;
        case EraScore::NON_BARBARIAN_UNIT_SEA_KILLS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_NON_BARBARIAN_UNIT_SEA_KILLS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerNonBarbarianUnitSeaKilled(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerNonBarbarianUnitSeaKilled(ePlayer));
            break;
        case EraScore::SCIENCE_BUILDING_CONSTRUCTIONS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_SCIENCE_BUILDING_CONSTRUCTIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerScienceBuildingConstructed(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerScienceBuildingConstructed(ePlayer));
            break;
        case EraScore::CULTURE_BUILDING_CONSTRUCTIONS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CULTURE_BUILDING_CONSTRUCTIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerCultureBuildingConstructed(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerCultureBuildingConstructed(ePlayer));
            break;
        case EraScore::AERODROME_BUILDING_CONSTRUCTIONS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_AERODROME_BUILDING_CONSTRUCTIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerAerodromeBuildingConstructed(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerAerodromeBuildingConstructed(ePlayer));
            break;
        case EraScore::INDUSTRIAL_BUILDING_CONSTRUCTIONS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_INDUSTRIAL_BUILDING_CONSTRUCTIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerIndustrialBuildingConstructed(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerIndustrialBuildingConstructed(ePlayer));
            break;
        case EraScore::SPY_SUCCESSFUL_MISSIONS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_SPY_MISSIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerSpySuccessfulMission(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerSpySuccessfulMission(ePlayer));
            break;
        case EraScore::ARTIFACT_EXTRACTIONS:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_ARTIFACT_EXTRACTIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerArtifactExtracted(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerArtifactExtracted(ePlayer));
            break;
        case EraScore::GREAT_PEOPLE_EARNED:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_GREAT_PEOPLE_EARNED");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerGreatPersonEarned(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerGreatPersonEarned(ePlayer));
            break;
        case EraScore::CURRENT_TECH:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CURRENT_TECH_COMPLETIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerCurrentTech(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerCurrentTech(ePlayer));
            break;
        case EraScore::CURRENT_CIVIC:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_CURRENT_CIVIC_COMPLETIONS");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerCurrentCivic(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerCurrentCivic(ePlayer));
            break;
        case EraScore::NON_BARBARIAN_UNITS_KILLED_BY_GDR:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_NON_BARBARIAN_UNITS_KILLED_BY_GDR");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerNonBarbarianUnitKilledByGDR(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerNonBarbarianUnitKilledByGDR(ePlayer));
            break;
        case EraScore::UNIT_PROMOTIONS_EARNED:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_ERA_SCORE_UNIT_PROMOTIONS_EARNED");
            s << (bForPreviousEra ? pkInstance->GetPlayerPreviousEraScorePerUnitPromotionEarned(ePlayer)
                              : pkInstance->GetPlayerCurrentEraScorePerUnitPromotionEarned(ePlayer));
            break;
        default:
            break;
        }
    }
    return s.toUTF8();
}

// Linux XP2 RVA 0x278e3c0
::String::Basic IGameEras::GetTextForThresholdShiftType(Game::Eras* pkInstance, ThresholdShift type, PlayerTypes, bool) {
    Localization::String s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_UNKNOWN_SOURCE");
    if (pkInstance) {
        switch (type) {
        case ThresholdShift::CITIES:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_CITIES");
            s << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_CITY();
            break;
        case ThresholdShift::UNHAPPY_CITIES:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_UNHAPPY_CITIES");
            s << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_MISSING_AMENITY();
            break;
        case ThresholdShift::GOVERNMENT:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_GOVERNMENT");
            break;
        case ThresholdShift::INCOMPLETE_TECH:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_TECH");
            break;
        case ThresholdShift::INCOMPLETE_CIVIC:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_CIVIC");
            break;
        case ThresholdShift::INCOMPLETE_OLD_TECH:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_OLD_TECH");
            break;
        case ThresholdShift::INCOMPLETE_OLD_CIVIC:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_OLD_CIVIC");
            break;
        case ThresholdShift::PAST_GOLDEN_AGES:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_PAST_GOLDEN_AGES");
            s << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE();
            break;
        case ThresholdShift::PAST_DARK_AGES:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_PAST_DARK_AGES");
            s << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_PAST_DARK_AGE();
            break;
        case ThresholdShift::ANARCHY:
            s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_INCOMPLETE_ANARCHY");
            s << GameCore::Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_ANARCHY();
            break;
        case ThresholdShift::ERA_DEFINED:
            if (const auto* era = Definitions::GetEraDefinitions().Find(static_cast<uint>(pkInstance->GetCurrentEra()))) {
                s = Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_ERA_DEFINED");
                s << era->GetName();
            }
            break;
        default:
            break;
        }
    }
    return s.toUTF8();
}

// Linux XP2 RVA 0x278ca30
int32 IGameEras::lGetPlayerCurrentEraScoreBreakdown(lua_State* L) {
    Cache::Game::Eras* pkInstance = GetInstance(L, 1, true);
    PlayerTypes ePlayer = static_cast<PlayerTypes>(lua_tointeger(L, 2));

    eastl::vector<int, eastl::allocator> vScoreDeltas;
    pkInstance->GetPlayerCurrentEraScores(ePlayer, vScoreDeltas);
    eastl::vector<int, eastl::allocator> vScoreOldTotals;
    pkInstance->GetPlayerPreviousEraScores(ePlayer, vScoreOldTotals);

    int iNonZeroScores = 0;
    for (uint iIndex = 0; iIndex < vScoreDeltas.size(); iIndex++) {
        if (iIndex < vScoreOldTotals.size()) {
            vScoreDeltas[iIndex] -= vScoreOldTotals[iIndex];
            if (vScoreDeltas[iIndex] != 0) {
                iNonZeroScores++;
            }
        }
    }

    lua_createtable(L, iNonZeroScores, 0);

    if (iNonZeroScores > 0) {
        ::Lua::Table returnTable(L, -1);

        int iCurrentLuaTableIndex = 1;
        for (uint iIndex = 0; iIndex < vScoreDeltas.size(); iIndex++) {
            if (vScoreDeltas[iIndex] != 0) {
                lua_createtable(L, 0, 1);
                ::Lua::Table innerTable(L, -1);
                String::Basic sText = GetTextForEraScoreType(pkInstance, static_cast<EraScore>(iIndex), ePlayer, false);
                innerTable[sText.c_str()] = vScoreDeltas[iIndex];
                returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
                lua_pop(L, 1);
            }
        }
    }

    return 1;
}

// Linux XP2 RVA 0x278cd40
int32 IGameEras::lGetPlayerPreviousEraScoreBreakdown(lua_State* L) {
    Cache::Game::Eras* pkInstance = GetInstance(L, 1, true);
    PlayerTypes ePlayer = static_cast<PlayerTypes>(lua_tointeger(L, 2));

    eastl::vector<int, eastl::allocator> vScoreDeltas;
    pkInstance->GetPlayerPreviousEraScores(ePlayer, vScoreDeltas);
    eastl::vector<int, eastl::allocator> vScoreOldTotals;
    pkInstance->GetPlayerPreviousPreviousEraScores(ePlayer, vScoreOldTotals);

    int iNonZeroScores = 0;
    for (uint iIndex = 0; iIndex < vScoreDeltas.size(); iIndex++) {
        if (iIndex < vScoreOldTotals.size()) {
            vScoreDeltas[iIndex] -= vScoreOldTotals[iIndex];
            if (vScoreDeltas[iIndex] != 0) {
                iNonZeroScores++;
            }
        }
    }

    lua_createtable(L, iNonZeroScores, 0);

    if (iNonZeroScores > 0) {
        ::Lua::Table returnTable(L, -1);

        int iCurrentLuaTableIndex = 1;
        for (uint iIndex = 0; iIndex < vScoreDeltas.size(); iIndex++) {
            if (vScoreDeltas[iIndex] != 0) {
                lua_createtable(L, 0, 1);
                ::Lua::Table innerTable(L, -1);
                String::Basic sText = GetTextForEraScoreType(pkInstance, static_cast<EraScore>(iIndex), ePlayer, true);
                innerTable[sText.c_str()] = vScoreDeltas[iIndex];
                returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
                lua_pop(L, 1);
            }
        }
    }

    return 1;
}

// Linux XP2 RVA 0x278d700
int32 IGameEras::lGetPlayerDarkAgeThresholdBreakdown(lua_State* L) {
    Cache::Game::Eras* pkInstance = GetInstance(L, 1, true);
    PlayerTypes ePlayer = static_cast<PlayerTypes>(lua_tointeger(L, 2));

    eastl::vector<int, eastl::allocator> vShifts;
    pkInstance->GetPlayerThresholdShifts(ePlayer, vShifts);
    int iNonZeroShifts = 1;
    for (const int iShift : vShifts) {
        if (iShift != 0) {
            iNonZeroShifts++;
        }
    }

    lua_createtable(L, iNonZeroShifts, 0);

    ::Lua::Table returnTable(L, -1);

    int iCurrentLuaTableIndex = 1;

    lua_createtable(L, 0, 1);
    ::Lua::Table baseShiftTable(L, -1);
    String::Basic sBaseShiftText(Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_BASE_DARK_AGE").toUTF8());
    baseShiftTable[sBaseShiftText.c_str()] = pkInstance->GetPlayerDarkAgeBaseThreshold(ePlayer) - pkInstance->GetPlayerThresholdBaseline(ePlayer);
    returnTable.SetField(iCurrentLuaTableIndex++, baseShiftTable);
    lua_pop(L, 1);

    for (uint iIndex = 0; iIndex < vShifts.size(); iIndex++) {
        if (vShifts[iIndex] != 0) {
            lua_createtable(L, 0, 1);
            ::Lua::Table shiftTable(L, -1);
            String::Basic sText = GetTextForThresholdShiftType(pkInstance, static_cast<ThresholdShift>(iIndex), ePlayer, false);
            shiftTable[sText.c_str()] = vShifts[iIndex];
            returnTable.SetField(iCurrentLuaTableIndex++, shiftTable);
            lua_pop(L, 1);
        }
    }

    return 1;
}

// Linux XP2 RVA 0x278d320
int32 IGameEras::lGetPlayerGoldenAgeThresholdBreakdown(lua_State* L) {
    Cache::Game::Eras* pkInstance = GetInstance(L, 1, true);
    PlayerTypes ePlayer = static_cast<PlayerTypes>(lua_tointeger(L, 2));

    eastl::vector<int, eastl::allocator> vShifts;
    pkInstance->GetPlayerThresholdShifts(ePlayer, vShifts);
    int iNonZeroShifts = 1;
    for (const int iShift : vShifts) {
        if (iShift != 0) {
            iNonZeroShifts++;
        }
    }

    lua_createtable(L, iNonZeroShifts, 0);

    ::Lua::Table returnTable(L, -1);

    int iCurrentLuaTableIndex = 1;

    lua_createtable(L, 0, 1);
    ::Lua::Table baseShiftTable(L, -1);
    String::Basic sBaseShiftText(Localization::Lookup("LOC_ERA_REVIEW_POPUP_THRESHOLD_SHIFT_BASE_GOLDEN_AGE").toUTF8());
    baseShiftTable[sBaseShiftText.c_str()] = pkInstance->GetPlayerGoldenAgeBaseThreshold(ePlayer) - pkInstance->GetPlayerThresholdBaseline(ePlayer);
    returnTable.SetField(iCurrentLuaTableIndex++, baseShiftTable);
    lua_pop(L, 1);

    for (uint iIndex = 0; iIndex < vShifts.size(); iIndex++) {
        if (vShifts[iIndex] != 0) {
            lua_createtable(L, 0, 1);
            ::Lua::Table shiftTable(L, -1);
            String::Basic sText = GetTextForThresholdShiftType(pkInstance, static_cast<ThresholdShift>(iIndex), ePlayer, false);
            shiftTable[sText.c_str()] = vShifts[iIndex];
            returnTable.SetField(iCurrentLuaTableIndex++, shiftTable);
            lua_pop(L, 1);
        }
    }

    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278dae0
void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
