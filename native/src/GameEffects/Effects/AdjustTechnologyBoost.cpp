#include "GameEffects/Effects/AdjustTechnologyBoost.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23546e0
void GameEffects::Effects::AdjustTechnologyBoost::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23546f0
void GameEffects::Effects::AdjustTechnologyBoost::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2354700
void GameEffects::Effects::AdjustTechnologyBoost::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2354710
void GameEffects::Effects::AdjustTechnologyBoost::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2432a20
bool GameEffects::Effects::AdjustTechnologyBoost::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23545e0
const char * AdjustTechnologyBoost::GetTypeName() { return "EFFECT_ADJUST_TECHNOLOGY_BOOST"; }

// Linux XP2 RVA 0x23545f0
void AdjustTechnologyBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
