#include "GameEffects/Requirements/PlayerAtWarWithNeighbor.hpp"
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

// Linux XP2 RVA 0x23b7b80
const char * PlayerAtWarWithNeighbor::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_WITH_NEIGHBOR"; }

// Linux XP2 RVA 0x23b7b90
void PlayerAtWarWithNeighbor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b7ce0
// Linux XP2 RVA 0x23b7d60
PlayerAtWarWithNeighbor::~PlayerAtWarWithNeighbor() {
    m_onWarDeclaredHandle.Unsubscribe();
    m_onPeaceDeclaredHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
