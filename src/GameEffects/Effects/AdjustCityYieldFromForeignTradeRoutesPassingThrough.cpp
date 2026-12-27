#include "FixedPointT.inl"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityYieldFromForeignTradeRoutesPassingThrough.hpp"
#include "GameCore/City/Instance.inl"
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
#include "au/GameEffects/Effects/AdjustCityYieldFromForeignTradeRoutesPassingThrough.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349050
const char * AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_FROM_FOREIGN_TRADE_ROUTES_PASSING_THROUGH"; }

// Linux XP2 RVA 0x2349060
void AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2349070
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2349130
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Apply(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldFromForeignRoutesPassingThrough(m_eYield, GameCore::FixedPoint(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2349180
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Remove(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldFromForeignRoutesPassingThrough(m_eYield, GameCore::FixedPoint(static_cast<int>(0u - m_iAmount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityYieldFromForeignTradeRoutesPassingThrough.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>> autoregAdjustCityYieldFromForeignTradeRoutesPassingThrough;
}
