#include "GameEffects/Effects/AdjustDistrictGreatPersonPoints.hpp"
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

// Linux XP2 RVA 0x23a4a10
const char * AdjustDistrictGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x23a4a20
void AdjustDistrictGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
