#include "GameEffects/Effects/AdjustUnitPillageDistrictModifier.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a96c0
const char * AdjustUnitPillageDistrictModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER"; }

// Linux XP2 RVA 0x23a96d0
void AdjustUnitPillageDistrictModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
