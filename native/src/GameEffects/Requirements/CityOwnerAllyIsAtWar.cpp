#include "GameEffects/Requirements/CityOwnerAllyIsAtWar.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b3f80
void CityOwnerAllyIsAtWar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b41a0
// Linux XP2 RVA 0x23b4220
CityOwnerAllyIsAtWar::~CityOwnerAllyIsAtWar() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b3f70
const char* CityOwnerAllyIsAtWar::GetTypeName() {
    return "REQUIREMENT_CITY_OWNER_ALLY_AT_WAR";
}

} // namespace GameEffects::Requirements
