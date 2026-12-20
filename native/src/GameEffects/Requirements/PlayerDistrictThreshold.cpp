#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b9b10
void PlayerDistrictThreshold::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ba390
// Linux XP2 RVA 0x23ba460
PlayerDistrictThreshold::~PlayerDistrictThreshold() {
    m_OnCityBuilt.Unsubscribe();
    m_OnCityDestroyed.Unsubscribe();
    m_OnCityPopulationChanged.Unsubscribe();
    m_OnDistrictConstructed.Unsubscribe();
}

// Linux XP2 RVA 0x23b9b00
const char* PlayerDistrictThreshold::GetTypeName() {
    return "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD";
}

// Linux XP2 RVA 0x23ba540
void PlayerDistrictThreshold::OnCityBuilt(GameCore::City::Instance * city) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23ba590
void PlayerDistrictThreshold::OnCityDestroyed(const GameCore::City::Instance * city) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23ba5e0
void PlayerDistrictThreshold::OnCityPopulationChanged(const GameCore::City::Instance * city, int) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements
