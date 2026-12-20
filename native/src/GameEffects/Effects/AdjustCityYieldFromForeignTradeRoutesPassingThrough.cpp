#include "GameEffects/Effects/AdjustCityYieldFromForeignTradeRoutesPassingThrough.hpp"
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

// Linux XP2 RVA 0x2349050
const char * AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_FROM_FOREIGN_TRADE_ROUTES_PASSING_THROUGH"; }

// Linux XP2 RVA 0x2349060
void AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
