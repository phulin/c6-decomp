#include "GameEffects/Requirements/PlayerIsSameSecretSociety.hpp"

#include "GameEffects/Requirements/SecretSociety.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bfa30
const char* PlayerIsSameSecretSociety::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SAME_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23bfa40
void PlayerIsSameSecretSociety::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bfa50
bool PlayerIsSameSecretSociety::OnInitialize(const Simulation::Requirements::Parameters&) {
    auto* game = GameCore::Context::Globals::GetGame();
    if (!game || !game->effects) return false;
    auto& signals = game->effects->GetSignals();
    // Handle move assignment does not release a previous subscription.
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
    // Linux XP2 RVA 0x2415120
    const auto changed = [this](int player, int society) {
        OnSecretSocietyChanged(GameCore::PlayerTypes(player), GameCore::SecretSocietyTypes(society));
    };
    m_OnPlayerJoinedSecretSocietyHandle = signals.society_joined.SubscribeHandle(changed);
    m_OnPlayerLeftSecretSocietyHandle = signals.society_left.SubscribeHandle(changed);
    return true;
}

// Linux XP2 RVA 0x23bfb60
// Linux XP2 RVA 0x23bfbe0
PlayerIsSameSecretSociety::~PlayerIsSameSecretSociety() {
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bfc00
GameEffects::RequirementState PlayerIsSameSecretSociety::Test() {
    const auto* context = Simulation::SecretSocieties::QueryPlayer(GetContext());
    const auto* subject = Simulation::SecretSocieties::QueryPlayer(GetSubject());
    if (!context || !subject) return RequirementState::NotMet;
    const auto* manager = Simulation::SecretSocieties::CurrentManager();
    if (!manager) return RequirementState::NotMet;
    const auto first = static_cast<int>(context->GetPlayerId());
    const auto second = static_cast<int>(subject->GetPlayerId());
    return manager->AreMembersOfSameSociety(first, second) != -1 ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bfc80
void PlayerIsSameSecretSociety::OnSecretSocietyChanged(
    GameCore::PlayerTypes player, GameCore::SecretSocietyTypes) {
    const auto* context = Simulation::SecretSocieties::QueryPlayer(GetContext());
    const auto* subject = Simulation::SecretSocieties::QueryPlayer(GetSubject());
    if (context && subject && (context->GetPlayerId() == player || subject->GetPlayerId() == player))
        Invalidate();
}

// Linux XP2 RVA 0x25cae30
PlayerIsSameSecretSociety::PlayerIsSameSecretSociety() = default;

} // namespace GameEffects::Requirements

namespace Simulation::SecretSocieties {

const GameEffects::IPlayerInterface* QueryPlayer(const GameEffects::IRequirement::Object& object) {
    // The simulator exposes read-only references to the mutable XP2 modifier objects.
    auto* target = const_cast<GameEffects::IModifierObject*>(object.get());
    return target ? target->QueryInterface<GameEffects::IPlayerInterface>() : nullptr;
}

const GameCore::Game::SecretSocietyManager* CurrentManager() {
    const auto* game = GameCore::Context::Globals::GetGame();
    return game && game->components ? GameCore::Game::SecretSocietyManager::Get(*game->components) : nullptr;
}

} // namespace Simulation::SecretSocieties
