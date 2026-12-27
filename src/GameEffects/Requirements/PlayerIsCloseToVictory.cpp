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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "au/GameEffects/Requirements/PlayerIsCloseToVictory.cpp.h"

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

// Linux XP2 RVA 0x2386060
RequirementState PlayerIsCloseToVictory::Test() {
    RequirementState result = RequirementState::NotMet;
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target) {
        if (owner->GetPlayer()->GetDiplomaticAI().IsMajorThreat(target->GetPlayerId()))
            result = RequirementState::Met;
    }
    return result;
}

// Linux XP2 RVA 0x23860d0
void PlayerIsCloseToVictory::OnTurnStart(const GameEffects::PlayerReference player) {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context && context->GetPlayerId() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsCloseToVictory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsCloseToVictory>> autoregPlayerIsCloseToVictory;
}
