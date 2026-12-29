#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
    if (!analysis.Unit && analysis.Unit1 == static_cast<GameCore::UnitTypes>(-1) || !analysis.Player) return false;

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
