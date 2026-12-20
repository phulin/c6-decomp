#include "GameEffects/Effects/AdjustCivicBoost.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2349ac0
void GameEffects::Effects::AdjustCivicBoost::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2349ad0
void GameEffects::Effects::AdjustCivicBoost::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2349ae0
void GameEffects::Effects::AdjustCivicBoost::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2349af0
void GameEffects::Effects::AdjustCivicBoost::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2431780
bool GameEffects::Effects::AdjustCivicBoost::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23499d0
const char * AdjustCivicBoost::GetTypeName() { return "EFFECT_ADJUST_CIVIC_BOOST"; }

// Linux XP2 RVA 0x23499e0
void AdjustCivicBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
