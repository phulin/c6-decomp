#include "GameEffects/Effects/AdjustUnitFlankingBonusModifier.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357750
const char * AdjustUnitFlankingBonusModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_FLANKING_BONUS_MODIFIER"; }

// Linux XP2 RVA 0x2357760
void AdjustUnitFlankingBonusModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
