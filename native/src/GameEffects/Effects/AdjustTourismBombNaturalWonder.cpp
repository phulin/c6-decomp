#include "GameEffects/Effects/AdjustTourismBombNaturalWonder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7280
const char * AdjustTourismBombNaturalWonder::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_NATURAL_WONDER"; }

// Linux XP2 RVA 0x23d7290
void AdjustTourismBombNaturalWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
