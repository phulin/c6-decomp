#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameEffects/Effects/Policies.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Definition/References.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace Simulation::Policies {
namespace {

// Policy state is split from Culture in the simulator. Resolve it for the
// subject at dispatch time, including starting grants before turn upkeep.
template<class Apply>
bool WithPolicySlots(GameCore::Player::Instance& player, Apply apply) {
    auto* culture = player.EditCulture();
    if (!culture) return false;
    if (auto* upkeep = player.active_upkeep(); upkeep && upkeep->culture_turn.policies) {
        const auto& turn = upkeep->culture_turn;
        if (!turn.context || &turn.context->player != culture) return false;
        return apply({*turn.policies, *turn.context, turn.policy_signal, turn.report});
    }
    auto* grants = player.roster ? &player.roster->player.world.cities.grants : player.game ? player.game->grants : nullptr;
    if (!grants) return false;
    const auto owner = player.roster ? player.roster->player.owner : player.GetID();
    auto row = grants->players.find(owner);
    if (row == grants->players.end() || &row->second.culture != culture) return false;
    auto& state = row->second;
    const Context context{grants->policies, grants->civics, *culture, grants->techs, state.techs,
                          grants->game.GetCurrentGameTurn(), grants->ConfiguredEra(), player.era};
    return apply({state.policies, context, state.policy_observer});
}

bool ChangeGovernmentSlots(GameCore::Player::Instance& player, const GameCore::GovernmentTypes& government,
                           std::span<const GameCore::GovernmentSlotTypes> slots, std::span<const int> amounts,
                           decltype(&PlayerPolicies::SetGovernmentTypeSlotModifier) change) {
    if (slots.empty()) return true;
    return WithPolicySlots(player, [&](const SlotTarget& target) {
        for (std::size_t i = 0; i < slots.size(); ++i) {
            if (i >= amounts.size()) throw std::out_of_range("missing government slot amount");
            const auto type = static_cast<int>(slots[i]);
            const auto amount = amounts[i];
            for (auto count = amount > 0 ? amount : -amount; count > 0; --count)
                (target.policies.*change)(target.context, static_cast<int>(government), type, amount > 0,
                                          target.observe, target.report);
        }
        return true;
    });
}

} // namespace
} // namespace Simulation::Policies

namespace GameEffects::Effects {

// Linux XP2 RVA 0x248dae0
AdjustGovernmentSlotType::AdjustGovernmentSlotType() = default;

// Linux XP2 RVA 0x234cec0
bool AdjustGovernmentSlotType::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_GovernmentSlotType = GameCore::GovernmentSlotTypes(
        args.GetDefinitionIndex("GovernmentSlotType", GameCore::Definitions::GetGovernmentSlotDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234cf30
bool AdjustGovernmentSlotType::Apply(PlayerReference player) {
    return Simulation::Policies::WithPolicySlots(*player, [&](const Simulation::Policies::SlotTarget& t) {
        t.policies.SetModifiedPolicySlot(t.context, int(m_GovernmentSlotType), true, t.observe, t.report);
        return true;
    });
}

// Linux XP2 RVA 0x234cf50
bool AdjustGovernmentSlotType::Remove(PlayerReference player) {
    return Simulation::Policies::WithPolicySlots(*player, [&](const Simulation::Policies::SlotTarget& t) {
        t.policies.RemoveModifiedPolicySlot(t.context, int(m_GovernmentSlotType), true, t.observe, t.report);
        return true;
    });
}

// Linux XP2 RVA 0x25a2a30
ReplaceGovernmentSlotType::ReplaceGovernmentSlotType() = default;

// Linux XP2 RVA 0x23aee10
bool ReplaceGovernmentSlotType::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eAddedGovernmentSlotType = GameCore::GovernmentSlotTypes(
        args.GetDefinitionIndex("AddedGovernmentSlotType", GameCore::Definitions::GetGovernmentSlotDefinitions(), -1));
    m_eReplacedGovernmentSlotType = GameCore::GovernmentSlotTypes(
        args.GetDefinitionIndex("ReplacedGovernmentSlotType", GameCore::Definitions::GetGovernmentSlotDefinitions(), -1));
    m_bReplacesAll = args.GetBooleanValue("ReplacesAll", false);
    return true;
}

// Linux XP2 RVA 0x23aeef0
bool ReplaceGovernmentSlotType::Apply(PlayerReference player) {
    return Simulation::Policies::WithPolicySlots(*player, [&](const Simulation::Policies::SlotTarget& t) {
        t.policies.SetReplacedPolicySlot(t.context, int(m_eReplacedGovernmentSlotType),
            int(m_eAddedGovernmentSlotType), m_bReplacesAll, t.observe, t.report);
        return true;
    });
}

// Linux XP2 RVA 0x23aef20
bool ReplaceGovernmentSlotType::Remove(PlayerReference player) {
    return Simulation::Policies::WithPolicySlots(*player, [&](const Simulation::Policies::SlotTarget& t) {
        t.policies.RemoveReplacedPolicySlot(t.context, int(m_eReplacedGovernmentSlotType),
            int(m_eAddedGovernmentSlotType), t.observe, t.report);
        return true;
    });
}

// Linux XP2 RVA 0x25f3b80
AdjustGovernmentSlots::AdjustGovernmentSlots() = default;

// Linux XP2 RVA 0x23d0a50
bool AdjustGovernmentSlots::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_GovernmentType = GameCore::GovernmentTypes(
        args.GetDefinitionIndex("GovernmentType", GameCore::Definitions::GetGovernmentDefinitions(), UINT32_MAX));
    ArgumentProcessor::ArgumentIndexList slots;
    const auto end = args.GetDefinitionIndices("GovernmentSlotType", GameCore::Definitions::GetGovernmentSlotDefinitions(), slots);
    m_GovernmentSlotTypes.clear();
    m_GovernmentSlotTypes.reserve(slots.size());
    for (auto it = slots.begin(); it != end; ++it)
        m_GovernmentSlotTypes.push_back(GameCore::GovernmentSlotTypes(*it));

    std::array<int, 32> amounts;
    const auto last = args.GetNumericValues("Amount", amounts);
    m_Amounts.clear();
    m_Amounts.reserve(amounts.size());
    for (auto it = amounts.begin(); it != last; ++it)
        m_Amounts.push_back(GameCore::FixedPoint::AsInt(*it));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0bf0
bool AdjustGovernmentSlots::Apply(PlayerReference player) {
    return Simulation::Policies::ChangeGovernmentSlots(*player, m_GovernmentType, m_GovernmentSlotTypes, m_Amounts,
        &Simulation::Policies::PlayerPolicies::SetGovernmentTypeSlotModifier);
}

// Linux XP2 RVA 0x23d0cb0
bool AdjustGovernmentSlots::Remove(PlayerReference player) {
    return Simulation::Policies::ChangeGovernmentSlots(*player, m_GovernmentType, m_GovernmentSlotTypes, m_Amounts,
        &Simulation::Policies::PlayerPolicies::RemoveGovernmentTypeSlotModifier);
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cea0
const char* AdjustGovernmentSlotType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNMENT_SLOT_TYPE"; }

// Linux XP2 RVA 0x234ceb0
void AdjustGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d0a30
const char* AdjustGovernmentSlots::GetTypeName() { return "EFFECT_ADJUST_GOVERNMENT_SLOTS"; }

// Linux XP2 RVA 0x23d0a40
void AdjustGovernmentSlots::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aeda0
const char* ReplaceGovernmentSlotType::GetTypeName() { return "EFFECT_REPLACE_PLAYER_GOVERNMENT_SLOT_TYPE"; }

// Linux XP2 RVA 0x23aedb0
void ReplaceGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("AddedGovernmentSlotType")
        .ArgumentType("database")
        .IsRequired();
    info.Argument("ReplacedGovernmentSlotType")
        .ArgumentType("database")
        .IsRequired();
}

} // namespace GameEffects::Effects
