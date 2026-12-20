#include "GameEffects/Requirements/PlayerConqueredXCityStates.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237cc60
void PlayerConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237cec0
// Linux XP2 RVA 0x237cf30
PlayerConqueredXCityStates::~PlayerConqueredXCityStates() {
    m_OnCityConqueredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237cc50
const char* PlayerConqueredXCityStates::GetTypeName() {
    return "REQUIREMENT_PLAYER_CONQUERED_X_CITY_STATES";
}

} // namespace GameEffects::Requirements
