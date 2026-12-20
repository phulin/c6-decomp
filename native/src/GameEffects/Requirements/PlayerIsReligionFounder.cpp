#include "GameEffects/Requirements/PlayerIsReligionFounder.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386be0
const char * PlayerIsReligionFounder::GetTypeName() { return "REQUIREMENT_PLAYER_IS_RELIGION_FOUNDER"; }

// Linux XP2 RVA 0x2386bf0
void PlayerIsReligionFounder::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
