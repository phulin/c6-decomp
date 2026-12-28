#include "GameEffects/Requirements/PlayerHasSameGovernment.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Culture.hpp"
#include "au/GameEffects/Requirements/PlayerHasSameGovernment.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385120
const char * PlayerHasSameGovernment::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_SAME_GOVERNMENT"; }

// Linux XP2 RVA 0x2385130
void PlayerHasSameGovernment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23851f0
// Linux XP2 RVA 0x2385250
PlayerHasSameGovernment::~PlayerHasSameGovernment() {
    m_OnGovernmentChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2385140
bool PlayerHasSameGovernment::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGovernmentChangedEventHandle = signals.OnGovernmentEnacted.Subscribe(
        // Linux XP2 RVA 0x2403b10
        [this](const GameCore::Player::Instance* player, GameCore::GovernmentTypes government) {
            OnGovernmentChanged(player, government);
        });
    return true;
}

// Linux XP2 RVA 0x2385270
RequirementState PlayerHasSameGovernment::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner) {
        if (target) {
            const auto* context = owner->GetPlayer();
            const auto* subject = target->GetPlayer();
            const auto government = context->GetCulture().GetCurrentGovernment();
            if (government == subject->GetCulture().GetCurrentGovernment())
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23852f0
void PlayerHasSameGovernment::OnGovernmentChanged(const GameCore::Player::Instance* player, GameCore::GovernmentTypes) {
    const auto playerID = player->GetID();
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner) {
        if (target) {
            if (owner->GetPlayerId() == playerID || target->GetPlayerId() == playerID)
                Invalidate();
        }
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasSameGovernment.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasSameGovernment>> autoregPlayerHasSameGovernment;
}
