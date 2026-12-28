#include "GameEffects/Requirements/PlayerHasHighestRankInAnyVictory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include <climits>
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "au/GameEffects/Requirements/PlayerHasHighestRankInAnyVictory.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bdd40
void PlayerHasHighestRankInAnyVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23be0f0
void PlayerHasHighestRankInAnyVictory::OnGameTurnIncremented() { Invalidate(); }

// Linux XP2 RVA 0x23bde00
// Linux XP2 RVA 0x23bde60
PlayerHasHighestRankInAnyVictory::~PlayerHasHighestRankInAnyVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bdd30
const char* PlayerHasHighestRankInAnyVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_WINNING_ANY_VICTORY";
}

// Linux XP2 RVA 0x23bdd50
bool PlayerHasHighestRankInAnyVictory::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24146a0
        [this](GameCore::Player::Instance* const&) {
            OnGameTurnIncremented();
        });
    return true;
}

// Linux XP2 RVA 0x23bde80
RequirementState PlayerHasHighestRankInAnyVictory::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return RequirementState::NotMet;
    const auto& object = GetSubject();
    const auto* subject = object->QueryInterface<IPlayerInterface>();
    if (!subject) subject = object->QueryInterface<IPlayerInterface>();
    if (!subject) return RequirementState::NotMet;
    const auto id = subject->GetPlayerId();
    const auto* game = context->GetGame();
    if (!game) return RequirementState::NotMet;
    const auto& majors = game->GetPlayerManager().GetAliveMajors();
    for (const auto* victory : GameCore::Definitions::GetVictoryDefinitions()) {
        const auto* player = game->GetPlayerManager().GetValidPlayer(id);
        int current = 0, total = INT_MAX;
        const auto& manager = game->GetVictoryManager();
        const auto team = player->GetTeam();
        manager.GetVictoryProgress(team, static_cast<GameCore::VictoryTypes>(victory->GetCollectionIndex()),
                                   current, total);
        const float progress = static_cast<float>(current) / static_cast<float>(total);
        for (const auto* rival : majors) {
            int other = 0, target = INT_MAX;
            const auto rivalTeam = rival->GetTeam();
            if (rivalTeam == player->GetTeam()) continue;
            const auto& victories = game->GetVictoryManager();
            const auto competitor = rival->GetTeam();
            victories.GetVictoryProgress(competitor, static_cast<GameCore::VictoryTypes>(victory->GetCollectionIndex()),
                                          other, target);
            if (static_cast<float>(other) / static_cast<float>(target) >= progress) {
                goto nextVictory;
            }
        }
        return RequirementState::Met;
nextVictory:
        ;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasHighestRankInAnyVictory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>> autoregPlayerHasHighestRankInAnyVictory;
}
