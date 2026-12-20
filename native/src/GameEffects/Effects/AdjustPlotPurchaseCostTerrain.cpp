#include "GameEffects/Effects/AdjustPlotPurchaseCostTerrain.hpp"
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

// Linux XP2 RVA 0x23d5fd0
const char * AdjustPlotPurchaseCostTerrain::GetTypeName() { return "EFFECT_ADJUST_PLOT_PURCHASE_COST_TERRAIN"; }

// Linux XP2 RVA 0x23d5fe0
void AdjustPlotPurchaseCostTerrain::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
