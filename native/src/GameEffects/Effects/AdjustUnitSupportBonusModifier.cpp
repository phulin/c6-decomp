#include "GameEffects/Effects/AdjustUnitSupportBonusModifier.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b850
const char * AdjustUnitSupportBonusModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_SUPPORT_BONUS_MODIFIER"; }

// Linux XP2 RVA 0x235b860
void AdjustUnitSupportBonusModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
