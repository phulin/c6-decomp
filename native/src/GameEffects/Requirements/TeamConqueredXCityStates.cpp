#include "GameEffects/Requirements/TeamConqueredXCityStates.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2391a70
void TeamConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2391e50
// Linux XP2 RVA 0x2391f20
TeamConqueredXCityStates::~TeamConqueredXCityStates() {
    m_OnCityConqueredEventHandle.Unsubscribe();
    m_OnCityCededEventHandle.Unsubscribe();
    m_OnCityReturnedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2391a60
const char* TeamConqueredXCityStates::GetTypeName() {
    return "REQUIREMENT_TEAM_CONQUERED_X_CITY_STATES";
}

} // namespace GameEffects::Requirements
