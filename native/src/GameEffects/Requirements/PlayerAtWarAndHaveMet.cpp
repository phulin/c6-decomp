#include "GameEffects/Requirements/PlayerAtWarAndHaveMet.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7390
const char * PlayerAtWarAndHaveMet::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_AND_HAS_MET"; }

// Linux XP2 RVA 0x23b73a0
void PlayerAtWarAndHaveMet::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
