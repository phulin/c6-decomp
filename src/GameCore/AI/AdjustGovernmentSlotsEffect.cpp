#include "GameCore/AI/AdjustGovernmentSlotsEffect.hpp"
#include "Simulation/YieldAnalysis.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/Culture/Policies.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7ec0
GameEffectAnalysis::AnalysisData* AdjustGovernmentSlotsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto slot = processor.GetDefinitionIndex("GovernmentSlotType", Definitions::GetGovernmentSlotDefinitions(),
                                                   UINT32_MAX);
    if (slot == UINT32_MAX) return nullptr;
    auto data = std::make_unique<GovernmentData>();
    data->m_slotType = GovernmentSlotTypes(slot);
    return data.release();
}

// Linux XP2 RVA 0x20c7f90
bool AdjustGovernmentSlotsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto& data = *static_cast<const GovernmentData*>(baseData);
    const auto& player = *analysis.Player;
    const auto* upkeep = player.active_upkeep();
    if (!upkeep || !upkeep->culture_turn.policies) return false;
    const auto& policies = *upkeep->culture_turn.policies;
    FixedPoint best{};
    for (const auto& policy : Definitions::GetPolicyDefinitions()) {
        const auto id = policy->GetCollectionIndex();
        if (policies.IsPolicyActive(id)) continue;
        if (data.m_slotType != GovernmentSlotTypes{-1} && policy->GetSlotReference()->GetCollectionIndex() != unsigned(data.m_slotType)) continue;
        const auto value = player.GetCultureAI().GetValueOfPolicy(PolicyTypes(id));
        if (value > best) best = value;
    }
    Simulation::YieldAnalysis::Accumulate(analysis, best.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dea10
AdjustGovernmentSlotsEffect::GovernmentData::GovernmentData() = default;

// Linux XP2 RVA 0x20e1610
AdjustGovernmentSlotsEffect::GovernmentData::~GovernmentData() = default;

} // namespace GameCore::AI
