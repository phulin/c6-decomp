#include "GameEffects/Effects/AdjustCityPopulation.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347330
const char * AdjustCityPopulation::GetTypeName() { return "EFFECT_ADJUST_CITY_POPULATION"; }

// Linux XP2 RVA 0x2347340
void AdjustCityPopulation::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
