#include "GameEffects/Effects/AdjustFreeTechBoostWonderEra.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x234c9a0
bool GameEffects::Effects::AdjustFreeTechBoostWonderEra::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c8c0
const char * AdjustFreeTechBoostWonderEra::GetTypeName() { return "EFFECT_ADJUST_FREE_TECH_BOOST_WONDER_ERA"; }

// Linux XP2 RVA 0x234c8d0
void AdjustFreeTechBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
