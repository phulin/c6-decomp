#include "FixedPointT.inl"
#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/AdjustUnitCannotAttackEffect.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/AdjustUnitCannotAttackEffect.cpp.h"

namespace GameCore::AI {

extern AiTargetType TARGET_RELIGIOUS_UNIT;

// Linux XP2 RVA 0x20cd3a0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitCannotAttackEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20cd3b0
bool AdjustUnitCannotAttackEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.Unit && analysis.Unit1 == static_cast<GameCore::UnitTypes>(-1)) {
        return false;
    }
    if (!analysis.Player) return false;

    const GameCore::ReligionTypes myReligion =
        analysis.Player->GetReligiousAI().GetFavoredReligion();
    if (myReligion == static_cast<GameCore::ReligionTypes>(-1)) return true;

    const auto& cities = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCities();
    unsigned numUnconvertedCities = 0;
    for (const GameCore::AI::CityKnowledge& cityKnowledge : cities) {
        if (cityKnowledge.TimeSinceSeen() <= 2 &&
            cityKnowledge.GetReligion() != myReligion) {
            ++numUnconvertedCities;
        }
    }

    const GameCore::AI::TargetList targets =
        analysis.Player->GetTargets().GetTargetList().Filter(
            // Linux XP2 RVA 0x20dc8d0
            [](const GameCore::AI::AiTarget& target) {
                return target.TargetType == TARGET_RELIGIOUS_UNIT;
            });
    if (targets.size() >= (numUnconvertedCities >> 1)) {
        const GameCore::FixedPoint valueReduction{
            float(targets.size()) / float(numUnconvertedCities)};
        analysis.ExpectedBonusValue -= ValueManager::DiscountTimedIncomeStream(
            valueReduction, GameCore::FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
