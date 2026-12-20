#include "GameCore/AI/AdjustGovernmentSlotsAllPlayersEffect.hpp"
#include "Simulation/YieldAnalysis.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/Culture/Policies.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6690
GameEffectAnalysis::AnalysisData* AdjustGovernmentSlotsAllPlayersEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto slot = processor.GetDefinitionIndex("GovernmentSlotType", Definitions::GetGovernmentSlotDefinitions(),
                                                   UINT32_MAX);
    if (slot == UINT32_MAX) return nullptr;
    auto data = std::make_unique<GovernmentData>();
    data->m_slotType = GovernmentSlotTypes(slot);
    data->m_amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20c67c0
bool AdjustGovernmentSlotsAllPlayersEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player || analysis.Government == GovernmentTypes{-1}) return true;
    const auto& data = *static_cast<const GovernmentData*>(baseData);
    const auto& player = *analysis.Player;
    const auto* upkeep = player.active_upkeep();
    if (!upkeep || !upkeep->culture_turn.policies) return false;
    const auto& policies = *upkeep->culture_turn.policies;
    if (policies.current != int(analysis.Government)) return true;
    const bool self = player.GetID() == int(analysis.Opponent);
    if (self && data.m_amount < 0) analysis.ExpectedBonusValue = 0;
    if (self ? data.m_amount <= 0 : data.m_amount >= 0) return true;
    if (!upkeep->culture_turn.context) return false;
    const auto& context = *upkeep->culture_turn.context;
    const bool any = Definitions::GetGovernmentSlotDefinitions().At(unsigned(data.m_slotType))->IsAllowsAnyPolicy();
    FixedPoint best{};
    for (const auto& policy : Definitions::GetPolicyDefinitions()) {
        const auto id = policy->GetCollectionIndex();
        if (policies.IsPolicyObsolete(context, id) || policies.IsPolicyBanned(id) ||
            !policies.IsPolicyUnlocked(context, id)) continue;
        if (policies.IsPolicyActive(id)) continue;
        if (!any && policy->GetSlotReference()->GetCollectionIndex() != unsigned(data.m_slotType)) continue;
        const auto value = player.GetCultureAI().GetValueOfPolicy(PolicyTypes(id));
        if (value > best) best = value;
    }
    const unsigned slots = data.m_amount < 0 ? 0u - unsigned(data.m_amount) : unsigned(data.m_amount);
    Simulation::YieldAnalysis::Accumulate(analysis, int(slots * unsigned(best.AsInt())));
    return true;
}

// Linux XP2 RVA 0x20de850
AdjustGovernmentSlotsAllPlayersEffect::GovernmentData::GovernmentData() = default;

// Linux XP2 RVA 0x20e14f0
AdjustGovernmentSlotsAllPlayersEffect::GovernmentData::~GovernmentData() = default;

} // namespace GameCore::AI
