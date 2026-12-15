#include "GameEffects/Requirements/PlayerHasAtLeastNumBuildings.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Requirements/Scenario.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameEffects::Requirements {

PlayerHasAtLeastNumBuildings::PlayerHasAtLeastNumBuildings(Simulation::Requirements::Scenario& data) : data_(&data) {}

// Linux XP2 RVA 0x237f540
void PlayerHasAtLeastNumBuildings::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace scenario_events = Simulation::Modifiers::Events;

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237f7e0
// Linux XP2 RVA 0x237f890
PlayerHasAtLeastNumBuildings::~PlayerHasAtLeastNumBuildings() {
    if (m_OnBuildingConstructed) m_OnBuildingConstructed();
    if (m_OnBuildingDestroyed) m_OnBuildingDestroyed();
    if (m_OnBuildingPillageChanged) m_OnBuildingPillageChanged();
}

// Linux XP2 RVA 0x237f550
bool PlayerHasAtLeastNumBuildings::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    if (!data_) return false;
    const auto args = data_->Arguments(parameters);
    m_Amount = FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 0));
    m_eBuilding = args.GetDefinitionIndex("BuildingType", data_->buildings, UINT32_MAX);
    if (m_OnBuildingConstructed) m_OnBuildingConstructed();
    if (m_OnBuildingDestroyed) m_OnBuildingDestroyed();
    if (m_OnBuildingPillageChanged) m_OnBuildingPillageChanged();
    auto& signals = data_->Game().GetSignals();
    m_OnBuildingConstructed = signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x2400eb0
        [this](const GameCore::City::Instance* city, int type, auto...) { OnBuildingChanged(city, type); });
    m_OnBuildingDestroyed = signals.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x2400f90
        [this](const GameCore::City::Instance* city, int type, auto...) { OnBuildingChanged(city, type); });
    m_OnBuildingPillageChanged = signals.building_pillage_changed.Subscribe(
        // Linux XP2 RVA 0x2401070
        [this](const GameCore::City::Instance* city, int type, auto...) { OnBuildingChanged(city, type); });
    return true;
}

// Linux XP2 RVA 0x237f8b0
GameEffects::RequirementState PlayerHasAtLeastNumBuildings::Test() {
    auto* view = data_->Query<Simulation::Modifiers::Events::PlayerInterface>(GetContext());
    const auto* player = view ? view->GetPlayer() : nullptr;
    const auto* stats = player ? player->GetStats() : nullptr;
    return stats && stats->score && stats->GetNumBuildingsOfType(m_eBuilding) >= m_Amount ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237f900
void PlayerHasAtLeastNumBuildings::OnBuildingChanged(const GameCore::City::Instance* city, int) {
    if (!city) return;
    auto* view = data_->Query<Simulation::Modifiers::Events::PlayerInterface>(GetContext());
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (player && player->GetID() == city->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements
