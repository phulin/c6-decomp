#include "GameEffects/Effects/AdjustFreeCivicBoostWonderEra.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x234c7c0
bool GameEffects::Effects::AdjustFreeCivicBoostWonderEra::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c6e0
const char * AdjustFreeCivicBoostWonderEra::GetTypeName() { return "EFFECT_ADJUST_FREE_CIVIC_BOOST_WONDER_ERA"; }

// Linux XP2 RVA 0x234c6f0
void AdjustFreeCivicBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
