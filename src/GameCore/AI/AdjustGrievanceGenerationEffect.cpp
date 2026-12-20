#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustGrievanceGenerationEffect.hpp"

#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c8330
GameEffectAnalysis::AnalysisData* AdjustGrievanceGenerationEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &GrievanceData::m_amount);
}

// Linux XP2 RVA 0x20c8420
bool AdjustGrievanceGenerationEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrievanceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return true;
    const auto* game = analysis.Player->game;
    const auto* relations = game ? DiplomaticRelationsFor(*analysis.Player) : nullptr;
    if (!relations) return false;
    const int owner = analysis.Player->GetID();
    const int target = int(analysis.Opponent);
    FixedPoint total{0};
    if (owner == target) {
        const auto& diplomacy = relations->player(owner);
        if (data->m_amount > 0)
            for (int other : game->GetAliveMajorIDs())
                total += FixedPoint{diplomacy.GetGrievancesFromPlayer(other, *relations)};
        if (!(total > FixedPoint{0})) return true;
    } else {
        const auto& diplomacy = relations->player(target);
        if (data->m_amount >= 0) return true;
        total = FixedPoint{diplomacy.GetGrievancesFromPlayer(owner, *relations)};
    }
    total = total.ScaleByPercentage(FixedPoint{data->m_amount}, nullptr);
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_GRIEVANCE")};
    const auto amount = ValueManager::NormalizePseudoYields(total, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dea50
AdjustGrievanceGenerationEffect::GrievanceData::GrievanceData() = default;

// Linux XP2 RVA 0x20e1650
AdjustGrievanceGenerationEffect::GrievanceData::~GrievanceData() = default;

} // namespace GameCore::AI
