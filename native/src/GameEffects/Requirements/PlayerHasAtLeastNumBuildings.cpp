#include "GameEffects/Requirements/PlayerHasAtLeastNumBuildings.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237f540
void PlayerHasAtLeastNumBuildings::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237f7e0
// Linux XP2 RVA 0x237f890
PlayerHasAtLeastNumBuildings::~PlayerHasAtLeastNumBuildings() {
    m_OnBuildingConstructed.Unsubscribe();
    m_OnBuildingDestroyed.Unsubscribe();
    m_OnBuildingPillageChanged.Unsubscribe();
}

// Linux XP2 RVA 0x237f530
const char* PlayerHasAtLeastNumBuildings::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS";
}

// Linux XP2 RVA 0x237f8b0
RequirementState PlayerHasAtLeastNumBuildings::Test() {
    if (const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()) {
        if (player->GetStats().GetNumBuildingsOfType(m_eBuilding) >= m_Amount)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
