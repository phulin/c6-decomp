#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_TradeRouteDisable.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>> autoregTradeRouteDisable;
}
