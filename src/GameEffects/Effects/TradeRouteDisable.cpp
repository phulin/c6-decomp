#include "GameEffects/Effects/TradeRouteDisable.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/TradeRouteDisable.cpp.h"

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

// Linux XP2 RVA 0x23dd9e0
bool TradeRouteDisable::Apply(GameEffects::PlayerReference player) {
    if (m_DisableInternationalMajor) {
        player->EditTrade().ChangeInternationalMajorsTradeDisabledCount(1);
    }
    if (m_DisableInternationalMinor) {
        player->EditTrade().ChangeInternationalMinorsTradeDisabledCount(1);
    }
    if (m_DisableDomestic) {
        player->EditTrade().ChangeDomesticTradeDisabledCount(1);
    }
    return true;
}

// Linux XP2 RVA 0x23dda50
bool TradeRouteDisable::Remove(GameEffects::PlayerReference player) {
    if (m_DisableInternationalMajor) {
        player->EditTrade().ChangeInternationalMajorsTradeDisabledCount(-1);
    }
    if (m_DisableInternationalMinor) {
        player->EditTrade().ChangeInternationalMinorsTradeDisabledCount(-1);
    }
    if (m_DisableDomestic) {
        player->EditTrade().ChangeDomesticTradeDisabledCount(-1);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/TradeRouteDisable.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>> autoregTradeRouteDisable;
}
