#include "GameEffects/Requirements/TouristsExceedStaycationers.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2395ba0
void TouristsExceedStaycationers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2395c60
// Linux XP2 RVA 0x2395cc0
TouristsExceedStaycationers::~TouristsExceedStaycationers() {
    m_OnPlayerTurnStartedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2395b90
const char* TouristsExceedStaycationers::GetTypeName() {
    return "REQUIREMENT_TOURISTS_EXCEED_STAYCATIONERS";
}

} // namespace GameEffects::Requirements
