#include "GameEffects/Effects/AdjustUnitAttackRange.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23554d0
const char * AdjustUnitAttackRange::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_RANGE"; }

// Linux XP2 RVA 0x23554e0
void AdjustUnitAttackRange::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
