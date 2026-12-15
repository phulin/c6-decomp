#include "GameEffects/Requirements/PlayerIsDifferentSecretSociety.hpp"

#include "GameEffects/Requirements/SecretSociety.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bf2c0
const char* PlayerIsDifferentSecretSociety::GetTypeName() { return "REQUIREMENT_PLAYER_IS_DIFFERENT_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23bf2d0
void PlayerIsDifferentSecretSociety::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bf2e0
bool PlayerIsDifferentSecretSociety::OnInitialize(const Simulation::Requirements::Parameters&) {
    auto* game = GameCore::Context::Globals::GetGame();
    if (!game || !game->effects) return false;
    auto& signals = game->effects->GetSignals();
    // Handle move assignment does not release a previous subscription.
    m_OnPlayerDiscoveredSecretSocietyHandle.Unsubscribe();
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
    // Linux XP2 RVA 0x2414f60
    const auto changed = [this](int player, int society) {
        OnSecretSocietyChanged(GameCore::PlayerTypes(player), GameCore::SecretSocietyTypes(society));
    };
    m_OnPlayerDiscoveredSecretSocietyHandle = signals.society_discovered.SubscribeHandle(changed);
    m_OnPlayerJoinedSecretSocietyHandle = signals.society_joined.SubscribeHandle(changed);
    m_OnPlayerLeftSecretSocietyHandle = signals.society_left.SubscribeHandle(changed);
    return true;
}

// Linux XP2 RVA 0x23bf460
// Linux XP2 RVA 0x23bf510
PlayerIsDifferentSecretSociety::~PlayerIsDifferentSecretSociety() {
    m_OnPlayerDiscoveredSecretSocietyHandle.Unsubscribe();
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bf530
GameEffects::RequirementState PlayerIsDifferentSecretSociety::Test() {
    const auto* context = Simulation::SecretSocieties::QueryPlayer(GetContext());
    const auto* subject = Simulation::SecretSocieties::QueryPlayer(GetSubject());
    if (!context || !subject) return RequirementState::NotMet;
    const auto* manager = Simulation::SecretSocieties::CurrentManager();
    if (!manager) return RequirementState::NotMet;
    const auto first = static_cast<int>(context->GetPlayerId());
    const auto second = static_cast<int>(subject->GetPlayerId());
    return manager->IsKnownMemberOfDifferentSociety(first, second) ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bf5b0
void PlayerIsDifferentSecretSociety::OnSecretSocietyChanged(
    GameCore::PlayerTypes player, GameCore::SecretSocietyTypes) {
    const auto* context = Simulation::SecretSocieties::QueryPlayer(GetContext());
    const auto* subject = Simulation::SecretSocieties::QueryPlayer(GetSubject());
    if (context && subject && (context->GetPlayerId() == player || subject->GetPlayerId() == player))
        Invalidate();
}

// Linux XP2 RVA 0x25c95e0
PlayerIsDifferentSecretSociety::PlayerIsDifferentSecretSociety() = default;

} // namespace GameEffects::Requirements
