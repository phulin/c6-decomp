#include "GameEffects/Requirements/PlayerHappinessLead.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bb420
const char * PlayerHappinessLead::GetTypeName() { return "REQUIREMENT_PLAYER_HAPPINESS_LEAD"; }

// Linux XP2 RVA 0x23bb430
void PlayerHappinessLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bb7f0
// Linux XP2 RVA 0x23bb8e0
PlayerHappinessLead::~PlayerHappinessLead() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
