#include "GameEffects/Requirements/SpecificLeaderEliminated.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/SpecificLeaderEliminated.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23917c0
void SpecificLeaderEliminated::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23918e0
// Linux XP2 RVA 0x2391940
SpecificLeaderEliminated::~SpecificLeaderEliminated() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23917b0
const char* SpecificLeaderEliminated::GetTypeName() {
    return "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED";
}

// Linux XP2 RVA 0x23917d0
bool SpecificLeaderEliminated::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eSpecificLeader = static_cast<GameCore::LeaderTypes>(arguments.GetDefinitionIndex(
        "LeaderType", GameCore::Definitions::GetLeaderDefinitions(), -1));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2407e80
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x2391a50
void SpecificLeaderEliminated::OnPlayerTurnStart(const GameEffects::PlayerReference &) {
    Invalidate();
}

// Linux XP2 RVA 0x2391960
RequirementState SpecificLeaderEliminated::Test() {
    const auto* view = GetContext()->QueryInterface<IGameInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* game = view->GetGame();
    if (!game || !game->IsInitialized()) return RequirementState::NotMet;
    for (const auto* player : game->GetPlayerManager().GetWasEverAlive()) {
        const auto id = player->GetConfiguration().GetLeaderTypeID();
        const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned>(id));
        if (static_cast<unsigned>(m_eSpecificLeader) == leader->GetCollectionIndex() && !player->IsAlive())
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/SpecificLeaderEliminated.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::SpecificLeaderEliminated>> autoregSpecificLeaderEliminated;
}
