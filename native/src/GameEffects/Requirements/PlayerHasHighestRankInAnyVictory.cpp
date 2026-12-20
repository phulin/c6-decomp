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
    m_OnGameTurnIncrementedEventHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24146a0
        [this](GameCore::Player::Instance*) {
            OnGameTurnIncremented();
        });
    return true;
}

} // namespace GameEffects::Requirements
