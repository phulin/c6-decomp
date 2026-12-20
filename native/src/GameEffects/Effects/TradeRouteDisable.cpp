#include "GameEffects/Effects/TradeRouteDisable.hpp"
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

// Linux XP2 RVA 0x23dd900
const char * TradeRouteDisable::GetTypeName() { return "EFFECT_TRADE_ROUTE_DISABLE"; }

// Linux XP2 RVA 0x23dd910
void TradeRouteDisable::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dd920
bool TradeRouteDisable::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_DisableInternationalMajor = args.GetBooleanValue("InternationalMajors", false);
    m_DisableInternationalMinor = args.GetBooleanValue("InternationalMinors", false);
    m_DisableDomestic = args.GetBooleanValue("Domestic", false);
    return true;
}

} // namespace GameEffects::Effects
