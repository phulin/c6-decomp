#include "GameEffects/Effects/AdjustCityHappinessGreatPerson.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2346cd0
const char * AdjustCityHappinessGreatPerson::GetTypeName() { return "EFFECT_ADJUST_CITY_HAPPINESS_GREAT_PERSON"; }

// Linux XP2 RVA 0x2346ce0
void AdjustCityHappinessGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
