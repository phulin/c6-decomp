#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/DisableGrievanceDecayEffect.hpp"

#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d17f0
GameEffectAnalysis::AnalysisData* DisableGrievanceDecayEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    if (!processor.GetBooleanValue("Disable", false)) return nullptr;
    auto data = std::make_unique<GrievanceDecayData>();
    data->m_disable = true;
    return data.release();
}

// Linux XP2 RVA 0x20d18c0
bool DisableGrievanceDecayEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!analysis.Player) return true;
    const auto* game = analysis.Player->game;
    const auto* relations = game ? DiplomaticRelationsFor(*analysis.Player) : nullptr;
    if (!relations) return false;
    const int owner = analysis.Player->GetID();
    unsigned sum = 0;
    for (int other : game->GetAliveMajors())
        if (other != owner) sum += unsigned(relations->player(other).GetGrievancesFromPlayer(owner, *relations));
    if (int(sum) <= 0) return true;
    if (!baseData) return false;
    if (!static_cast<const GrievanceDecayData*>(baseData)->m_disable) return true;
    const FixedPoint total{int(sum)};
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_GRIEVANCE")};
    const auto amount = ValueManager::NormalizePseudoYields(total, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20df970
DisableGrievanceDecayEffect::GrievanceDecayData::GrievanceDecayData() = default;

// Linux XP2 RVA 0x20e1e20
DisableGrievanceDecayEffect::GrievanceDecayData::~GrievanceDecayData() = default;

} // namespace GameCore::AI
