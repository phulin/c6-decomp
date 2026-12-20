#include "GameEffects/Requirements/PlayerIsSameSecretSociety.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"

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
    auto& signals = parameters.GameEffects.GetSignals();
    // Linux XP2 RVA 0x2415120
    const auto changed = [this](GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety) {
        OnSecretSocietyChanged(ePlayer, eSecretSociety);
    };
    m_OnPlayerJoinedSecretSocietyHandle = signals.OnPlayerJoinedSecretSociety.Subscribe(changed);
    m_OnPlayerLeftSecretSocietyHandle = signals.OnPlayerLeftSecretSociety.Subscribe(changed);
    return true;
}

} // namespace GameEffects::Requirements
