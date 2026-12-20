#include "GameEffects/Requirements/PlayerAllianceLevelWithPlayer.hpp"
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

// Linux XP2 RVA 0x23b6ee0
const char * PlayerAllianceLevelWithPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_LEAST_ALLIANCE_LEVEL_WITH_EMERGENCY_PLAYER"; }

// Linux XP2 RVA 0x23b6ef0
void PlayerAllianceLevelWithPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b6e60
// Linux XP2 RVA 0x23b6ec0
PlayerAllianceLevelWithPlayer::~PlayerAllianceLevelWithPlayer() {
    m_OnAllianceLevelIncreasedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
