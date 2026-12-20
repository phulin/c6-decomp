#include "GameEffects/Effects/GrantPlayerSpecificTechBoostGreatPerson.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236c0a0
void GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x236c0b0
void GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x236c0c0
void GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x236c0d0
void GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x236c1b0
bool GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236bf90
const char * GrantPlayerSpecificTechBoostGreatPerson::GetTypeName() { return "EFFECT_GRANT_PLAYER_SPECIFIC_TECH_BOOST_GREAT_PERSON"; }

// Linux XP2 RVA 0x236bfa0
void GrantPlayerSpecificTechBoostGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
