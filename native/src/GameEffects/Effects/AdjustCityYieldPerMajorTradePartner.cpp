#include "GameEffects/Effects/AdjustCityYieldPerMajorTradePartner.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23496b0
const char * AdjustCityYieldPerMajorTradePartner::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_MAJOR_TRADE_PARTNER"; }

// Linux XP2 RVA 0x23496c0
void AdjustCityYieldPerMajorTradePartner::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
