#include "GameEffects/Effects/AdjustUnitPurchaseCost.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235aae0
const char * AdjustUnitPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_UNIT_PURCHASE_COST"; }

// Linux XP2 RVA 0x235aaf0
void AdjustUnitPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
