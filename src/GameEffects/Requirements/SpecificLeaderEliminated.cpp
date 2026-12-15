#include "GameEffects/Requirements/SpecificLeaderEliminated.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Requirements/Scenario.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Definition/Leader.hpp"

namespace GameEffects::Requirements {

SpecificLeaderEliminated::SpecificLeaderEliminated(Simulation::Requirements::Scenario& data) : data_(&data) {}

// Linux XP2 RVA 0x23917c0
void SpecificLeaderEliminated::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace scenario_events = Simulation::Modifiers::Events;

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23918e0
// Linux XP2 RVA 0x2391940
SpecificLeaderEliminated::~SpecificLeaderEliminated() {
    if (m_OnPlayerTurnStartHandle) m_OnPlayerTurnStartHandle();
}

// Linux XP2 RVA 0x23917d0
bool SpecificLeaderEliminated::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    if (!data_) return false;
    const auto args = data_->Arguments(parameters);
    m_eSpecificLeader = args.GetDefinitionIndex("LeaderType", data_->leaders, UINT32_MAX);
    if (m_OnPlayerTurnStartHandle) m_OnPlayerTurnStartHandle();
    auto& signals = data_->Game().GetSignals();
    m_OnPlayerTurnStartHandle = signals.player_turn_start.Subscribe(
        // Linux XP2 RVA 0x2407e80
        [this](int player) { OnPlayerTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2391960
GameEffects::RequirementState SpecificLeaderEliminated::Test() {
    const auto context = data_->Resolve(GetContext());
    const auto* interface = context ? context->QueryInterface<IGameInterface>() : nullptr;
    const auto* view = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(interface);
    const auto* game = view ? view->GetInitializer() : nullptr;
    if (!game || !game->IsInitialized()) return GameEffects::RequirementState::NotMet;
    const auto& manager = game->GetPlayerManager();
    for (const auto id : manager.GetWasEverAlive()) {
        if (!manager.GetPlayer(id)) continue;
        const auto* row = data_->leaders.Find(manager.GetConfiguration(id).GetLeaderTypeID());
        if (row && row->GetCollectionIndex() == std::uint32_t(m_eSpecificLeader) &&
            !manager.turn_state(id).IsAlive()) return GameEffects::RequirementState::AlwaysMet;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2391a50
void SpecificLeaderEliminated::OnPlayerTurnStart(int) {
    Invalidate();
}

} // namespace GameEffects::Requirements
