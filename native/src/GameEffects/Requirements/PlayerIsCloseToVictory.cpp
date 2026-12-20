#include "GameEffects/Requirements/PlayerIsCloseToVictory.hpp"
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

// Linux XP2 RVA 0x2386050
void PlayerIsCloseToVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385f10
// Linux XP2 RVA 0x2385f70
PlayerIsCloseToVictory::~PlayerIsCloseToVictory() {
    m_OnOwnerTurnStart.Unsubscribe();
}

// Linux XP2 RVA 0x2386040
const char* PlayerIsCloseToVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_CLOSE_TO_VICTORY";
}

// Linux XP2 RVA 0x2385f90
bool PlayerIsCloseToVictory::OnInitialize(const RequirementParameters& parameters) {
    m_OnOwnerTurnStart = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2404180
        [this](GameCore::Player::Instance* a) {
            OnTurnStart(a);
        });
    return true;
}

// Linux XP2 RVA 0x252d500
PlayerIsCloseToVictory::PlayerIsCloseToVictory() = default;

} // namespace GameEffects::Requirements
