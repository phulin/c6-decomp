#include "GameEffects/Requirements/PlayerReligionReceived.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2388b50
const char * PlayerReligionReceived::GetTypeName() { return "REQUIREMENT_PLAYER_RELIGION_RECEIVED"; }

// Linux XP2 RVA 0x2388b60
void PlayerReligionReceived::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2388c20
// Linux XP2 RVA 0x2388c80
PlayerReligionReceived::~PlayerReligionReceived() {
    m_OnCityChangesReligionEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
