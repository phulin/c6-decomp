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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bf2c0
const char * PlayerIsDifferentSecretSociety::GetTypeName() { return "REQUIREMENT_PLAYER_IS_DIFFERENT_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23bf2d0
void PlayerIsDifferentSecretSociety::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bf460
// Linux XP2 RVA 0x23bf510
PlayerIsDifferentSecretSociety::~PlayerIsDifferentSecretSociety() {
    m_OnPlayerDiscoveredSecretSocietyHandle.Unsubscribe();
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bf2e0
bool PlayerIsDifferentSecretSociety::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    // Linux XP2 RVA 0x2414f60
    const auto changed = [this](GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety) {
        OnSecretSocietyChanged(ePlayer, eSecretSociety);
    };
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

// Linux XP2 RVA 0x23bf5b0
void PlayerIsDifferentSecretSociety::OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes) {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target && (owner->GetPlayerId() == ePlayer || target->GetPlayerId() == ePlayer))
        Invalidate();
}

} // namespace GameEffects::Requirements
