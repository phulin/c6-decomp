#include "GameEffects/Requirements/UnitHasAbility.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Requirements/Scenario.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Definition/UnitAbility.hpp"

namespace GameEffects::Requirements {

UnitHasAbility::UnitHasAbility(Simulation::Requirements::Scenario& data) : data_(&data) {}

// Linux XP2 RVA 0x2396cb0
void UnitHasAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace scenario_events = Simulation::Modifiers::Events;

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396e30
// Linux XP2 RVA 0x2396eb0
UnitHasAbility::~UnitHasAbility() {
    if (m_OnUnitAbilityEarnedHandle) m_OnUnitAbilityEarnedHandle();
    if (m_OnUnitAbilityRevokedHandle) m_OnUnitAbilityRevokedHandle();
}

// Linux XP2 RVA 0x2396cc0
bool UnitHasAbility::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    if (!data_) return false;
    const auto args = data_->Arguments(parameters);
    m_AbilityType = args.GetDefinitionIndex("UnitAbilityType", data_->abilities, UINT32_MAX);
    if (m_OnUnitAbilityEarnedHandle) m_OnUnitAbilityEarnedHandle();
    if (m_OnUnitAbilityRevokedHandle) m_OnUnitAbilityRevokedHandle();
    auto& signals = data_->Game().GetSignals();
    auto changed =
        // Linux XP2 RVA 0x2409910
        [this](const GameCore::Unit::Instance* unit, int ability) { OnUnitAbilityChanged(unit, ability); };
    m_OnUnitAbilityEarnedHandle = signals.unit_ability_earned.Subscribe(changed);
    m_OnUnitAbilityRevokedHandle = signals.unit_ability_revoked.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2396ed0
GameEffects::RequirementState UnitHasAbility::Test() {
    auto* view = data_->Query<Simulation::Modifiers::Events::UnitInterface>(GetSubject());
    const auto* subject = view ? view->GetUnit() : nullptr;
    return subject && subject->veteran.HasAbility(m_AbilityType) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2396f20
void UnitHasAbility::OnUnitAbilityChanged(const GameCore::Unit::Instance* unit, int ability) {
    auto* view = data_->Query<Simulation::Modifiers::Events::UnitInterface>(GetSubject());
    const auto* subject = view ? view->GetUnit() : nullptr;
    if (subject && unit && Simulation::UnitLifetime::GetComponentID(*subject) == Simulation::UnitLifetime::GetComponentID(*unit)
        && m_AbilityType == ability) Invalidate();
}

} // namespace GameEffects::Requirements
