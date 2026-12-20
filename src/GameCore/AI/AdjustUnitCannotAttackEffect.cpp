#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustUnitCannotAttackEffect.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cd3a0
GameEffectAnalysis::AnalysisData* AdjustUnitCannotAttackEffect::InitializeData(
    const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20cd3b0
bool AdjustUnitCannotAttackEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if ((!analysis.Unit && int(analysis.Unit1) == -1) || !analysis.Player) return false;
    const auto religion = analysis.Player->GetReligiousAI().GetFavoredReligion();
    if (int(religion) == -1) return true;
    const auto& targets = analysis.Player->GetTargets();
    unsigned cities = 0;
    for (const auto& city : targets.GetKnowledgeBase().GetKnownCities())
        if (city.TimeSinceSeen() <= 2 && city.GetReligion() != religion) ++cities;
    const auto key = AiTargetType(Utilities::MakeHash("TARGET_RELIGIOUS_CIVILIAN"));
    const auto type = targets.targetTypes ? Types::GetTypeIndexT(*targets.targetTypes, key) : Types::GetIndex(key);
    // Linux XP2 RVA 0x20dc8d0
    const auto religious = targets.GetTargetList().Filter([type](const AiTarget& target) {
        return target.TargetType == type;
    });
    if (religious.size() >= cities / 2) {
        const FixedPoint ratio{float(religious.size()) / float(cities)};
        const auto penalty = ValueManager::DiscountTimedIncomeStream(ratio, FixedPoint{analysis.DiscountRate},
                                                                     analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) - unsigned(penalty.AsInt()));
    }
    return true;
}

} // namespace GameCore::AI
