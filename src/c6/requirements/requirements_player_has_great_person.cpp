#include "c6/requirements/requirements_player_has_great_person.hpp"
#include "c6/requirements/scenario.hpp"
#include "c6/initialization/player_events.hpp"
#include "GameCore/Definition/great_person_individual.hpp"
#include "GameCore/Definition/great_person_class.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x23bd7b0
void PlayerHasGreatPerson::GetTypeInfo(GameEffects::TypeInfo&) {}

namespace scenario_events = c6::modifiers::events;

// Linux XP2 RVA 0x23bda60
// Linux XP2 RVA 0x23bdb30
PlayerHasGreatPerson::~PlayerHasGreatPerson() {
    if (m_OnGreatPersonCreated) m_OnGreatPersonCreated();
    if (m_OnGreatPersonActivated) m_OnGreatPersonActivated();
    if (m_OnUnitRetreated) m_OnUnitRetreated();
    if (m_OnUnitDestroyed) m_OnUnitDestroyed();
}

// Linux XP2 RVA 0x23bd7c0
bool PlayerHasGreatPerson::OnInitialize(const c6::requirements::Parameters& parameters) {
    if (!data_) return false;
    const auto args = data_->Arguments(parameters);
    m_eGreatPerson = args.GetDefinitionIndex("GreatPersonIndividual", data_->individuals, UINT32_MAX);
    if (m_OnGreatPersonCreated) m_OnGreatPersonCreated();
    if (m_OnGreatPersonActivated) m_OnGreatPersonActivated();
    if (m_OnUnitRetreated) m_OnUnitRetreated();
    if (m_OnUnitDestroyed) m_OnUnitDestroyed();
    auto& signals = data_->Game().GetSignals();
    m_OnGreatPersonCreated = signals.great_person_created.Subscribe(
        // Linux XP2 RVA 0x2414320
        [this](const initialization::StartingUnit* unit, auto...) { OnUnitChanged(unit); });
    m_OnGreatPersonActivated = signals.great_person_activated.Subscribe(
        // Linux XP2 RVA 0x2414400
        [this](const initialization::StartingUnit* unit, auto...) { OnUnitChanged(unit); });
    m_OnUnitRetreated = signals.unit_retreated.Subscribe(
        // Linux XP2 RVA 0x24144e0
        [this](const initialization::StartingUnit* unit, auto...) { OnUnitChanged(unit); });
    m_OnUnitDestroyed = signals.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x24145c0
        [this](const initialization::StartingUnit* unit, auto...) { OnUnitChanged(unit); });
    return true;
}

// Linux XP2 RVA 0x23bdb50
c6::requirements::State PlayerHasGreatPerson::Test() {
    auto* view = data_->Query<scenario_events::PlayerInterface>(GetContext());
    const auto* player = view ? view->GetPlayer() : nullptr;
    const auto* units = player ? player->GetUnits() : nullptr;
    if (!units) return NotMet;
    for (const auto& [id, unit] : units->units) {
        if (!unit.IsGreatPerson() || unit.operations.IsDelayedDeath()) continue;
        const auto person = unit.GetGreatPerson();
        // XP2 looks the individual index up in the class collection here.
        const auto* row = data_->classes.Find(m_eGreatPerson);
        if (row && std::uint32_t(person.individual) == row->GetCollectionIndex()) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23bdcc0
void PlayerHasGreatPerson::OnUnitChanged(const initialization::StartingUnit* unit) {
    auto* view = data_->Query<scenario_events::PlayerInterface>(GetContext());
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (unit && player && unit->GetOwner() == player->GetID()) Invalidate();
}

} // namespace c6::requirements
