#include "c6/requirements/requirements_unit_has_ability.hpp"
#include "c6/requirements/scenario.hpp"
#include "c6/initialization/player_events.hpp"
#include "GameCore/Definition/unit_ability.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x2396cb0
void UnitHasAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

namespace scenario_events = c6::modifiers::events;

// Linux XP2 RVA 0x2396e30
// Linux XP2 RVA 0x2396eb0
UnitHasAbility::~UnitHasAbility() {
    if (m_OnUnitAbilityEarnedHandle) m_OnUnitAbilityEarnedHandle();
    if (m_OnUnitAbilityRevokedHandle) m_OnUnitAbilityRevokedHandle();
}

// Linux XP2 RVA 0x2396cc0
bool UnitHasAbility::OnInitialize(const c6::requirements::Parameters& parameters) {
    if (!data_) return false;
    const auto args = data_->Arguments(parameters);
    m_AbilityType = args.GetDefinitionIndex("UnitAbilityType", data_->abilities, UINT32_MAX);
    if (m_OnUnitAbilityEarnedHandle) m_OnUnitAbilityEarnedHandle();
    if (m_OnUnitAbilityRevokedHandle) m_OnUnitAbilityRevokedHandle();
    auto& signals = data_->Game().GetSignals();
    auto changed =
        // Linux XP2 RVA 0x2409910
        [this](const initialization::StartingUnit* unit, int ability) { OnUnitAbilityChanged(unit, ability); };
    m_OnUnitAbilityEarnedHandle = signals.unit_ability_earned.Subscribe(changed);
    m_OnUnitAbilityRevokedHandle = signals.unit_ability_revoked.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2396ed0
c6::requirements::State UnitHasAbility::Test() {
    auto* view = data_->Query<scenario_events::UnitInterface>(GetSubject());
    const auto* subject = view ? view->GetUnit() : nullptr;
    return subject && subject->veteran.HasAbility(m_AbilityType) ? Met : NotMet;
}

// Linux XP2 RVA 0x2396f20
void UnitHasAbility::OnUnitAbilityChanged(const initialization::StartingUnit* unit, int ability) {
    auto* view = data_->Query<scenario_events::UnitInterface>(GetSubject());
    const auto* subject = view ? view->GetUnit() : nullptr;
    if (subject && unit && unit_lifetime::GetComponentID(*subject) == unit_lifetime::GetComponentID(*unit)
        && m_AbilityType == ability) Invalidate();
}

} // namespace c6::requirements
