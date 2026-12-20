#include "GameEffects/Effects/AdjustPlotPurchaseCost.hpp"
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

// Linux XP2 RVA 0x2352df0
const char * AdjustPlotPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_PLOT_PURCHASE_COST"; }

// Linux XP2 RVA 0x2352e00
void AdjustPlotPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
