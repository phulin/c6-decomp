#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerTradeRouteReligiousPressure.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteReligiousPressure.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d57a0
const char * AdjustPlayerTradeRouteReligiousPressure::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_RELIGIOUS_PRESSURE"; }

// Linux XP2 RVA 0x23d57b0
void AdjustPlayerTradeRouteReligiousPressure::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d57c0
bool AdjustPlayerTradeRouteReligiousPressure::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTradeRouteReligiousPressure.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>> autoregAdjustPlayerTradeRouteReligiousPressure;
}
