#pragma once
#include "GameCore/AI/AdjustDistrictGreatPersonEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
namespace GameCore::AI {
inline bool AdjustDistrictGreatPersonEffect::AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const {
    const auto* data = static_cast<const DistrictGppData*>(baseData);
    if (!data) return false;
    const auto value = ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizePseudoYields(FixedPoint{float(data->m_amount) * 0.5f},
            data->m_gppYieldType, analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}
}
