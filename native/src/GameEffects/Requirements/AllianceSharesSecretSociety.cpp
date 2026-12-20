#include "GameEffects/Requirements/AllianceSharesSecretSociety.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23afda0
const char * AllianceSharesSecretSociety::GetTypeName() { return "REQUIREMENT_ALLIANCE_SHARES_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23afdb0
void AllianceSharesSecretSociety::GetTypeInfo(GameEffects::TypeInfo &) {}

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

} // namespace GameEffects::Requirements
