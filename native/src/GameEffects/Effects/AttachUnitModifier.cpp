#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ab6f0
const char * AttachUnitModifier::GetTypeName() { return "EFFECT_ATTACH_UNIT_MODIFIER"; }

} // namespace GameEffects::Effects
