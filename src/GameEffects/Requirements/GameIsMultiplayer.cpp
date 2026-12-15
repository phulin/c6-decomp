#include "GameEffects/Requirements/GameIsMultiplayer.hpp"
#include "GameCore/Game/Initialization.hpp"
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
    const auto context = data_.Resolve(GetContext());
    const auto* interface = context ? context->QueryInterface<IGameInterface>() : nullptr;
    const auto* view = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(interface);
    const auto* game = view ? view->GetInitializer() : nullptr;
    if (!game) return GameEffects::RequirementState::NotMet;
    return game->config.IsAnyMultiplayer() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements
