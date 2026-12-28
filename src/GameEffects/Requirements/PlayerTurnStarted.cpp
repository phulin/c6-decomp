#include "GameEffects/Requirements/PlayerTurnStarted.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlayerTurnStarted.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23892b0
void PlayerTurnStarted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23893f0
GameEffects::RequirementState PlayerTurnStarted::Test() { return GameEffects::RequirementState::Met; }

// Linux XP2 RVA 0x2389370
// Linux XP2 RVA 0x23893d0
PlayerTurnStarted::~PlayerTurnStarted() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23892a0
const char* PlayerTurnStarted::GetTypeName() {
    return "REQUIREMENT_PLAYER_TURN_STARTED";
}

// Linux XP2 RVA 0x23892c0
bool PlayerTurnStarted::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2405240
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x2389400
void PlayerTurnStarted::OnPlayerTurnStart(const GameEffects::PlayerReference& player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerTurnStarted.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTurnStarted>> autoregPlayerTurnStarted;
}
