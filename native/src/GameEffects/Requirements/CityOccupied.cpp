#include "GameEffects/Requirements/CityOccupied.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b3850
void CityOccupied::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b3b60
// Linux XP2 RVA 0x23b3c50
CityOccupied::~CityOccupied() {
    m_OnCityOccupiedHandle.Unsubscribe();
    m_OnLastCityOccupiedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
    m_OnCityLoyaltyChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b3840
const char* CityOccupied::GetTypeName() {
    return "REQUIREMENT_CITY_OCCUPIED";
}

// Linux XP2 RVA 0x23b3c70
RequirementState CityOccupied::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;
    const auto* owner = context->GetPlayer();
    const auto* occupier = subject->GetPlayer();
    const auto ownerId = owner->GetID();
    const auto occupierId = occupier->GetID();
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (id == occupierId || (id != ownerId && m_onlyOwnersCity)) continue;
        const bool occupyingOriginalCity = occupier->GetDiplomacy().IsOccupyingOriginalCity(id);
        if (occupyingOriginalCity) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
