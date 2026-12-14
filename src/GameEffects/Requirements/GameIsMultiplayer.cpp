#include "GameEffects/Requirements/GameIsMultiplayer.hpp"
#include "GameEffects/Requirements/Scenario.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a320
const char* GameIsMultiplayer::GetTypeName() { return "REQUIREMENT_GAME_IS_MULTIPLAYER"; }

// Linux XP2 RVA 0x237a330
void GameIsMultiplayer::GetTypeInfo(GameEffects::TypeInfo&) {}

namespace scenario_events = Simulation::Modifiers::Events;

// Linux XP2 RVA 0x250f5f0
GameIsMultiplayer::GameIsMultiplayer(Simulation::Requirements::Scenario& data) : data_(data) {}

// Linux XP2 RVA 0x237a350
GameIsMultiplayer::~GameIsMultiplayer() = default;

// Linux XP2 RVA 0x237a340
bool GameIsMultiplayer::OnInitialize(const Simulation::Requirements::Parameters&) {
    return true;
}

// Linux XP2 RVA 0x237a370
GameEffects::RequirementState GameIsMultiplayer::Test() {
    auto* view = data_.Query<scenario_events::GameInterface>(GetContext());
    const auto* game = view ? view->GetGame() : nullptr;
    if (!game) return GameEffects::RequirementState::NotMet;
    return game->config.IsAnyMultiplayer() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements
