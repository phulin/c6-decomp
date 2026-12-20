#include "GameEffects/Requirements/AllianceCityHasRouteBetweenAllies.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23af9e0
void AllianceCityHasRouteBetweenAllies::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23afb30
// Linux XP2 RVA 0x23afbb0
AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies() {
    m_OnRouteStarted.Unsubscribe();
    m_OnRouteEnded.Unsubscribe();
}

// Linux XP2 RVA 0x23af9d0
const char* AllianceCityHasRouteBetweenAllies::GetTypeName() {
    return "REQUIREMENT_ALLIANCE_CITY_HAS_TRADE_ROUTE_WITH_ALLY";
}

} // namespace GameEffects::Requirements
