#include "GameEffects/Effects/AdjustGreatPersonPoints.hpp"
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

// Linux XP2 RVA 0x234d2e0
const char * AdjustGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x234d2f0
void AdjustGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
