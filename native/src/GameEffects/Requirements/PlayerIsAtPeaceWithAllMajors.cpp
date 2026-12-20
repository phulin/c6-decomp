#include "GameEffects/Requirements/PlayerIsAtPeaceWithAllMajors.hpp"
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

// Linux XP2 RVA 0x23bec40
const char * PlayerIsAtPeaceWithAllMajors::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_PEACE_WITH_ALL_MAJORS"; }

// Linux XP2 RVA 0x23bec50
void PlayerIsAtPeaceWithAllMajors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bee00
// Linux XP2 RVA 0x23beeb0
PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerMetHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
