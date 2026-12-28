#include "GameEffects/Requirements/PlayerIsDifferentSecretSociety.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "au/GameEffects/Requirements/PlayerIsDifferentSecretSociety.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bf2c0
const char * PlayerIsDifferentSecretSociety::GetTypeName() { return "REQUIREMENT_PLAYER_IS_DIFFERENT_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23bf2d0
void PlayerIsDifferentSecretSociety::GetTypeInfo(GameEffects::TypeInfo &) {}



// Linux XP2 RVA 0x23bf2e0
bool PlayerIsDifferentSecretSociety::OnInitialize(const RequirementParameters& parameters) {
    // Linux XP2 RVA 0x2414f60
    const auto changed = [this](GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety) {
        OnSecretSocietyChanged(ePlayer, eSecretSociety);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerDiscoveredSecretSocietyHandle = signals.OnPlayerDiscoveredSecretSociety.Subscribe(changed);
    m_OnPlayerJoinedSecretSocietyHandle = signals.OnPlayerJoinedSecretSociety.Subscribe(changed);
    m_OnPlayerLeftSecretSocietyHandle = signals.OnPlayerLeftSecretSociety.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23bf530
RequirementState PlayerIsDifferentSecretSociety::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target) {
        const auto& manager = GameCore::Game::SecretSocietyManager::Get();
        const auto first = owner->GetPlayerId();
        const auto second = target->GetPlayerId();
        if (manager.IsKnownMemberOfDifferentSociety(first, second))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}



} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsDifferentSecretSociety.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsDifferentSecretSociety>> autoregPlayerIsDifferentSecretSociety;
}

namespace GameEffects::Requirements {

PlayerIsDifferentSecretSociety::~PlayerIsDifferentSecretSociety() {
    m_OnPlayerDiscoveredSecretSocietyHandle.Unsubscribe();
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

void PlayerIsDifferentSecretSociety::OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes) {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target && (owner->GetPlayerId() == ePlayer || target->GetPlayerId() == ePlayer))
        Invalidate();
}

} // namespace GameEffects::Requirements
