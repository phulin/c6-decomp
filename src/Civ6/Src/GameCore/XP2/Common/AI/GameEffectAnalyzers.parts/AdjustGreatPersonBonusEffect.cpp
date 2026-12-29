#include <algorithm>

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustGreatPersonBonusEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_WONDER;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c86e0
GameEffectAnalysis::AnalysisData* AdjustGreatPersonBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto bonus = processor.GetStringValue("BonusType", nullptr);
    if (!amount || bonus.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3550, 0x33, 0) GpBonusData;
    data->m_percentageBonus = float(amount) * 0.01f;
    data->m_bonusType = GovernmentBonusTypes(Utilities::MakeHash(bonus.c_str()));
    return data;
}

// Linux XP2 RVA 0x20c8880
bool AdjustGreatPersonBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const GpBonusData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    FixedPoint expectedValue{0};

    switch (data->m_bonusType) {
    case GovernmentBonusTypes::GOVERNMENTBONUS_WONDER_CONSTRUCTION: { // 0x5953bf98, Wonder production
        FixedPoint totalProduction{0};
        for (const auto& city : analysis.Player->GetCities()) {
            totalProduction = std::max(totalProduction, city.GetYield(YIELD_PRODUCTION));
        }
        const FixedPoint modifierBonus = ValueManager::NormalizePseudoYields(
            data->m_percentageBonus, PSEUDOYIELD_WONDER, analysis.Player, static_cast<PlayerTypes>(-1));
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            totalProduction * modifierBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        [[fallthrough]];
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_COMBAT_EXPERIENCE: { // 0xc819e0a3, Combat experience
        const auto numUnits = analysis.Player->GetUnits().GetCount();
        const FixedPoint modifierBonus = ValueManager::NormalizePseudoYields(
            data->m_percentageBonus, PSEUDOYIELD_UNIT_COMBAT, analysis.Player, static_cast<PlayerTypes>(-1));
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            modifierBonus * FixedPoint{int(numUnits)} / FixedPoint{10},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        [[fallthrough]];
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_GREAT_PEOPLE: { // 0xf8705d00, Great Person generation
        for (const auto& gpClass : Definitions::GetGreatPersonClassDefinitions()) {
            const FixedPoint currentGpGeneration = analysis.Player->GetGreatPeoplePoints().GetPointsEarnedThisTurn(
                GreatPersonClassTypes(int(gpClass->GetCollectionIndex())));
            const FixedPoint bonusPoints = data->m_percentageBonus * currentGpGeneration;
            const auto pseudoYield = PseudoYieldTypes(int(gpClass->GetPseudoYieldReference()->GetCollectionIndex()));
            expectedValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizePseudoYields(
                    bonusPoints, pseudoYield, analysis.Player, static_cast<PlayerTypes>(-1)),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        }
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_ENVOYS: { // 0xe96ca959, Envoy generation
        const FixedPoint currentEnvoyGeneration = analysis.Player->GetInfluence().GetPointsPerTurn();
        const FixedPoint bonusPoints = data->m_percentageBonus * currentEnvoyGeneration;
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                bonusPoints, PSEUDOYIELD_INFLUENCE,
                analysis.Player, static_cast<PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_FAITH_PURCHASES: { // 0xc25143f9, Faith purchases
        if (analysis.Player->GetReligion().HasCreatedReligion()) {
            const FixedPoint halfFaith = std::min(analysis.Player->GetReligion().GetFaithBalance(), FixedPoint{150}) *
                FixedPoint{0.1f};
            const FixedPoint halfIncome = std::min(analysis.Player->GetReligion().GetFaithYield(), FixedPoint{100}) *
                FixedPoint{0.2f};
            expectedValue += ValueManager::DiscountFixedAmount(
                ValueManager::NormalizeYields(halfFaith, YIELD_GOLD, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
            expectedValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(halfIncome, YIELD_GOLD, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        }
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_GOLD_PURCHASES: { // 0x7530bd65, Gold purchases
        const FixedPoint halfTreasury = analysis.Player->GetTreasury().GetGoldBalance() * FixedPoint{0.5f};
        const FixedPoint halfIncome = analysis.Player->GetTreasury().GetGoldYield() * FixedPoint{0.5f};
        expectedValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(
                halfTreasury * data->m_percentageBonus, YIELD_GOLD, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(
                halfIncome * data->m_percentageBonus, YIELD_GOLD, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_UNIT_PRODUCTION: { // 0x3d5ff1a2, Unit production
        FixedPoint totalProduction{0};
        for (const auto& city : analysis.Player->GetCities()) {
            if (city.GetBuildQueue().GetCurrentProductionUnit() != static_cast<UnitTypes>(-1))
                totalProduction += city.GetYield(YIELD_PRODUCTION);
        }
        const FixedPoint combatDesire = std::min(ValueManager::NormalizePseudoYields(
            FixedPoint{1}, PSEUDOYIELD_UNIT_COMBAT, analysis.Player, static_cast<PlayerTypes>(-1)), FixedPoint{2});
        const FixedPoint modifierBonus = ValueManager::NormalizeYields(
            std::min(data->m_percentageBonus * totalProduction * combatDesire, FixedPoint{75}),
            YIELD_PRODUCTION, analysis.Player);
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            modifierBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_OVERALL_PRODUCTION: { // 0xc1a005d2, City production
        FixedPoint totalProduction{0};
        for (const auto& city : analysis.Player->GetCities())
            totalProduction += city.GetYield(YIELD_PRODUCTION);
        const FixedPoint modifierBonus = ValueManager::NormalizeYields(
            data->m_percentageBonus * totalProduction, YIELD_PRODUCTION, analysis.Player);
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            modifierBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_DISTRICT_PROJECTS: { // 0xbcfe99b8, Project production
        FixedPoint bestCityProjectValue{0};
        FixedPoint totalProjectValue{0};
        for (const auto& city : analysis.Player->GetCities()) {
            city.GetCityBuildAI().GetBestProject(bestCityProjectValue);
            if (bestCityProjectValue > FixedPoint{0}) totalProjectValue += bestCityProjectValue;
        }
        const FixedPoint modifierBonus = ValueManager::NormalizeYields(
            data->m_percentageBonus * totalProjectValue, YIELD_PRODUCTION, analysis.Player);
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            modifierBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    default:
        break;
    }

    analysis.ExpectedBonusValue += expectedValue.AsInt();
    return true;
}

} // namespace GameCore::AI
