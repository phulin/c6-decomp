#include "GameEffects/Requirements/PlayerIsAtPeace.hpp"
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

// Linux XP2 RVA 0x23be650
const char * PlayerIsAtPeace::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_PEACE"; }

// Linux XP2 RVA 0x23be660
void PlayerIsAtPeace::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
