#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsSameSecretSociety.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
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
