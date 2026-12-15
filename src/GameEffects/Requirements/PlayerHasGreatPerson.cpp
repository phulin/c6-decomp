#include "GameEffects/Requirements/PlayerHasGreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Requirements/Scenario.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"

namespace GameEffects::Requirements {

PlayerHasGreatPerson::PlayerHasGreatPerson(Simulation::Requirements::Scenario& data) : data_(&data) {}

// Linux XP2 RVA 0x23bd7b0
void PlayerHasGreatPerson::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace scenario_events = Simulation::Modifiers::Events;

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bda60
// Linux XP2 RVA 0x23bdb30
PlayerHasGreatPerson::~PlayerHasGreatPerson() {
    if (m_OnGreatPersonCreated) m_OnGreatPersonCreated();
    if (m_OnGreatPersonActivated) m_OnGreatPersonActivated();
    if (m_OnUnitRetreated) m_OnUnitRetreated();
    if (m_OnUnitDestroyed) m_OnUnitDestroyed();
}

// Linux XP2 RVA 0x23bd7c0
bool PlayerHasGreatPerson::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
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
        [this](const GameCore::Unit::Instance* unit, auto...) { OnUnitChanged(unit); });
    m_OnGreatPersonActivated = signals.great_person_activated.Subscribe(
        // Linux XP2 RVA 0x2414400
        [this](const GameCore::Unit::Instance* unit, auto...) { OnUnitChanged(unit); });
    m_OnUnitRetreated = signals.unit_retreated.Subscribe(
        // Linux XP2 RVA 0x24144e0
        [this](const GameCore::Unit::Instance* unit, auto...) { OnUnitChanged(unit); });
    m_OnUnitDestroyed = signals.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x24145c0
        [this](const GameCore::Unit::Instance* unit, auto...) { OnUnitChanged(unit); });
    return true;
}

// Linux XP2 RVA 0x23bdb50
GameEffects::RequirementState PlayerHasGreatPerson::Test() {
    auto* view = data_->Query<Simulation::Modifiers::Events::PlayerInterface>(GetContext());
    const auto* player = view ? view->GetPlayer() : nullptr;
    const auto* units = player ? player->GetUnits() : nullptr;
    if (!units) return GameEffects::RequirementState::NotMet;
    for (const auto& [id, unit] : units->units) {
        if (!unit.IsGreatPerson() || unit.operations.IsDelayedDeath()) continue;
        const auto& person = unit.GetGreatPerson();
        // XP2 looks the individual index up in the class collection here.
        const auto* row = data_->classes.Find(m_eGreatPerson);
        if (row && std::uint32_t(int(person.GetIndividual())) == row->GetCollectionIndex()) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bdcc0
void PlayerHasGreatPerson::OnUnitChanged(const GameCore::Unit::Instance* unit) {
    auto* view = data_->Query<Simulation::Modifiers::Events::PlayerInterface>(GetContext());
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (unit && player && unit->GetOwner() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
