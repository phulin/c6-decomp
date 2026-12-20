#include "GameEffects/Effects/AdjustNumUnitsSupported.hpp"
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

// Linux XP2 RVA 0x234de10
const char * AdjustNumUnitsSupported::GetTypeName() { return "EFFECT_ADJUST_NUM_UNITS_SUPPORTED"; }

// Linux XP2 RVA 0x234de20
void AdjustNumUnitsSupported::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
