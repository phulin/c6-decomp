#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "au/GameCore/AI/AdjustNoCapResourceEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9970
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNoCapResourceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c9980
bool AdjustNoCapResourceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (analysis.Player && analysis.Player->GetID() == analysis.Opponent &&
        analysis.Resource != ResourceTypes::NO_RESOURCE) {
        const int numResources = analysis.Player->GetResources().GetResourceAmount(
            analysis.Resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
        if (numResources > 1) {
            FixedPoint income(0);
            for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
                const FixedPoint cityIncome = ValueManager::AmenityValue(
                    *analysis.Player, city, 1, FixedPoint{analysis.DiscountRate},
                    analysis.StartTurn, analysis.TimeHorizon);
                income = income < cityIncome ? cityIncome : income;
            }
            analysis.ExpectedBonusValue += income.AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/AI/AdjustNoGreatPersonPtsEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9cf0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNoGreatPersonPtsEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c9d00
bool AdjustNoGreatPersonPtsEffect::Analyze(GameModifierAnalysis & analysis,
                                           const GameEffectAnalysis::AnalysisData *,
                                           AiMapChanges &) const {
    const GameCore::GreatPersonClassTypes gpClass = analysis.GreatPersonClass;
    FixedPoint income{0};
    if (analysis.Player->GetID() == analysis.Opponent) {
        for (GameCore::Player::Instance * const & major :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (major == analysis.Player) {
                income -= major->GetGreatPeoplePoints().GetPointsEarnedThisTurn(gpClass) *
                    FixedPoint{2};
            } else if (!analysis.Player->GetDiplomacy().HasAllied(major->GetID())) {
                income += major->GetGreatPeoplePoints().GetPointsEarnedThisTurn(gpClass);
            }
        }

        const FixedPoint netIncome =
            ValueManager::NormalizeYields(income, GameCore::YIELD_GOLD, analysis.Player);
        analysis.ExpectedBonusValue +=
            ValueManager::DiscountTimedIncomeStream(
                netIncome, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
                analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "au/GameCore/AI/AdjustOpenBordersInfluenceEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8ef0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustOpenBordersInfluenceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d8f00
bool AdjustOpenBordersInfluenceEffect::Analyze(
    GameModifierAnalysis & analysis, const AnalysisData *, AiMapChanges &) const {
    if (!analysis.Player) return true;

    for (GameCore::Player::Instance * MinorCiv :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
        if (MinorCiv->GetInfluence().GetSuzerain() != analysis.Player->GetID()) {
            analysis.ExpectedBonusValue += 10;
        }
    }
    return true;
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "au/GameCore/AI/AdjustTradeRouteImmunityEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc6f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteImmunityEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20cc700
bool AdjustTradeRouteImmunityEffect::Analyze(
    GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData *, AiMapChanges &) const {
    if (analysis.Player && analysis.Unit1 != static_cast<GameCore::UnitTypes>(-1) &&
        analysis.Player->GetTrade().GetOutgoingRouteCapacity() >
            analysis.Player->GetUnits().GetNumUnitsOfType(analysis.Unit1)) {
        analysis.ExpectedBonusValue += unsigned((ValueManager::TradeRouteValue(
            analysis.Player, GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon, 1) * GameCore::FixedPoint{0.01f}).AsInt());
    }
    return true;
}

} // namespace GameCore::AI
