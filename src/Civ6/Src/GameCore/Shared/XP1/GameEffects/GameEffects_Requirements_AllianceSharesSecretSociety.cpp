#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_AllianceSharesSecretSociety.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/AllianceSharesSecretSociety.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23afda0
const char * AllianceSharesSecretSociety::GetTypeName() { return "REQUIREMENT_ALLIANCE_SHARES_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23afdb0
void AllianceSharesSecretSociety::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aff20
void AllianceSharesSecretSociety::OnSecretSocietyChanged(GameCore::PlayerTypes player, GameCore::SecretSocietyTypes) {
    auto* context = const_cast<IModifierObject*>(GetContext().get());
    auto* alliance = context->QueryInterface<IAllianceInterface>();
    if (!alliance) return;
    const auto  c6b36 = alliance->GetAlliance(); auto& first = std::get<0>(c6b36); (void)first; auto& second = std::get<1>(c6b36); (void)second; auto& type = std::get<2>(c6b36); (void)type;
    if (player == first || player == second) Invalidate();
}

// Linux XP2 RVA 0x23aff70
// Linux XP2 RVA 0x23afff0
AllianceSharesSecretSociety::~AllianceSharesSecretSociety() {
    m_OnSecretSocietyLeftHandle.Unsubscribe();
    m_OnSecretSocietyJoinedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23afdc0
bool AllianceSharesSecretSociety::OnInitialize(const RequirementParameters& parameters) {
    // Linux XP2 RVA 0x240f250
    const auto changed = [this](GameCore::PlayerTypes player, GameCore::SecretSocietyTypes eSecretSociety) {
        OnSecretSocietyChanged(player, eSecretSociety);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnSecretSocietyJoinedHandle = signals.OnPlayerJoinedSecretSociety.Subscribe(changed);
    m_OnSecretSocietyLeftHandle = signals.OnPlayerLeftSecretSociety.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23afed0
RequirementState AllianceSharesSecretSociety::Test() {
    const auto* alliance = GetContext()->QueryInterface<IAllianceInterface>();
    if (alliance) {
        const auto  c6b37 = alliance->GetAlliance(); auto& first = std::get<0>(c6b37); (void)first; auto& second = std::get<1>(c6b37); (void)second; auto& type = std::get<2>(c6b37); (void)type;
        const auto society = GameCore::Game::SecretSocietyManager::Get().AreMembersOfSameSociety(first, second);
        if (society != GameCore::SecretSocietyTypes::NO_SECRET_SOCIETY) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceSharesSecretSociety>> autoregAllianceSharesSecretSociety;
}
