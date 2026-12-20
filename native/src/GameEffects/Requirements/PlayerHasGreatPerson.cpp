#include "GameEffects/Requirements/PlayerHasGreatPerson.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd7b0
void PlayerHasGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bda60
// Linux XP2 RVA 0x23bdb30
PlayerHasGreatPerson::~PlayerHasGreatPerson() {
    m_OnGreatPersonCreated.Unsubscribe();
    m_OnGreatPersonActivated.Unsubscribe();
    m_OnUnitRetreated.Unsubscribe();
    m_OnUnitDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x23bd7a0
const char* PlayerHasGreatPerson::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_GREAT_PERSON";
}

} // namespace GameEffects::Requirements
