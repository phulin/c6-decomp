#include "GameEffects/Effects/AdjustTourismBombValueImprovement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d74d0
const char * AdjustTourismBombValueImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d74e0
void AdjustTourismBombValueImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
