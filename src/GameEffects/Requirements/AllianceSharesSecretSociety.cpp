#include "GameEffects/Requirements/SecretSociety.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/AllianceSharesSecretSociety.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23afda0
const char* AllianceSharesSecretSociety::GetTypeName() { return "REQUIREMENT_ALLIANCE_SHARES_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23afdb0
void AllianceSharesSecretSociety::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23afdc0
bool AllianceSharesSecretSociety::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnSecretSocietyJoinedHandle.Unsubscribe();
    m_OnSecretSocietyLeftHandle.Unsubscribe();
    // Linux XP2 RVA 0x240f250
    const auto changed = [this](int player, int society) {
        OnSecretSocietyChanged(GameCore::PlayerTypes(player), GameCore::SecretSocietyTypes(society));
    };
    m_OnSecretSocietyJoinedHandle = signals.society_joined.SubscribeHandle(changed);
    m_OnSecretSocietyLeftHandle = signals.society_left.SubscribeHandle(changed);
    return true;
}

// Linux XP2 RVA 0x23afed0
RequirementState AllianceSharesSecretSociety::Test() {
    auto* context = const_cast<IModifierObject*>(GetContext().get());
    auto* alliance = context ? context->QueryInterface<IAllianceInterface>() : nullptr;
    if (!alliance) return RequirementState::NotMet;
    const auto [first, second, type] = alliance->GetAlliance();
    const auto* manager = Simulation::SecretSocieties::CurrentManager();
    return manager && manager->AreMembersOfSameSociety(int(first), int(second)) != -1
        ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23aff20
void AllianceSharesSecretSociety::OnSecretSocietyChanged(GameCore::PlayerTypes player, GameCore::SecretSocietyTypes) {
    auto* context = const_cast<IModifierObject*>(GetContext().get());
    auto* alliance = context ? context->QueryInterface<IAllianceInterface>() : nullptr;
    if (!alliance) return;
    const auto [first, second, type] = alliance->GetAlliance();
    if (player == first || player == second) Invalidate();
}

// Linux XP2 RVA 0x23aff70
// Linux XP2 RVA 0x23afff0
AllianceSharesSecretSociety::~AllianceSharesSecretSociety() {
    m_OnSecretSocietyLeftHandle.Unsubscribe();
    m_OnSecretSocietyJoinedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x25a5810
AllianceSharesSecretSociety::AllianceSharesSecretSociety() = default;

} // namespace GameEffects::Requirements
