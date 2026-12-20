#include "GameEffects/Requirements/PlayerCanEverEarnGreatPersonClass.hpp"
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

// Linux XP2 RVA 0x23b8230
void PlayerCanEverEarnGreatPersonClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b8350
// Linux XP2 RVA 0x23b83b0
PlayerCanEverEarnGreatPersonClass::~PlayerCanEverEarnGreatPersonClass() {
    m_OnGreatPersonCreated.Unsubscribe();
}

// Linux XP2 RVA 0x23b8220
const char* PlayerCanEverEarnGreatPersonClass::GetTypeName() {
    return "REQUIREMENT_PLAYER_CAN_EVER_EARN_GREAT_PERSON_CLASS";
}

} // namespace GameEffects::Requirements
