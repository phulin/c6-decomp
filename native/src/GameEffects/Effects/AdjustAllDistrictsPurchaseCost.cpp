#include "GameEffects/Effects/AdjustAllDistrictsPurchaseCost.hpp"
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

// Linux XP2 RVA 0x23cd130
const char * AdjustAllDistrictsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23cd140
void AdjustAllDistrictsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
