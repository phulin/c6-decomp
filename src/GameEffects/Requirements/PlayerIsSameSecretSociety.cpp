#include "GameEffects/Requirements/PlayerIsSameSecretSociety.hpp"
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
#include "au/GameEffects/Requirements/PlayerIsSameSecretSociety.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bfa30
const char * PlayerIsSameSecretSociety::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SAME_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23bfa40
void PlayerIsSameSecretSociety::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bfb60
// Linux XP2 RVA 0x23bfbe0
PlayerIsSameSecretSociety::~PlayerIsSameSecretSociety() {
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bfa50
bool PlayerIsSameSecretSociety::OnInitialize(const RequirementParameters& parameters) {
    // Linux XP2 RVA 0x2415120
    const auto changed = [this](GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety) {
        OnSecretSocietyChanged(ePlayer, eSecretSociety);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerJoinedSecretSocietyHandle = signals.OnPlayerJoinedSecretSociety.Subscribe(changed);
    m_OnPlayerLeftSecretSocietyHandle = signals.OnPlayerLeftSecretSociety.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23bfc00
RequirementState PlayerIsSameSecretSociety::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target) {
        const auto& manager = GameCore::Game::SecretSocietyManager::Get();
        const auto first = owner->GetPlayerId();
        const auto second = target->GetPlayerId();
        if (manager.AreMembersOfSameSociety(first, second) != GameCore::SecretSocietyTypes(-1))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}



} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsSameSecretSociety.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSameSecretSociety>> autoregPlayerIsSameSecretSociety;
}

namespace GameEffects::Requirements {

void PlayerIsSameSecretSociety::OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes) {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target && (owner->GetPlayerId() == ePlayer || target->GetPlayerId() == ePlayer))
        Invalidate();
}

} // namespace GameEffects::Requirements
