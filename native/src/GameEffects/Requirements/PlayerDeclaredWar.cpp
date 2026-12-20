#include "GameEffects/Requirements/PlayerDeclaredWar.hpp"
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

// Linux XP2 RVA 0x23b9420
const char * PlayerDeclaredWar::GetTypeName() { return "REQUIREMENT_PLAYER_DECLARED_WAR"; }

// Linux XP2 RVA 0x23b9430
void PlayerDeclaredWar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b9730
// Linux XP2 RVA 0x23b97b0
PlayerDeclaredWar::~PlayerDeclaredWar() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
