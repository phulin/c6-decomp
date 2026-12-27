#include "FixedPointT.inl"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityYieldPerMajorTradePartner.hpp"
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
#include "au/GameEffects/Effects/AdjustCityYieldPerMajorTradePartner.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23496b0
const char * AdjustCityYieldPerMajorTradePartner::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_MAJOR_TRADE_PARTNER"; }

// Linux XP2 RVA 0x23496c0
void AdjustCityYieldPerMajorTradePartner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23496d0
bool AdjustCityYieldPerMajorTradePartner::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_YieldType = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2349790
bool AdjustCityYieldPerMajorTradePartner::Apply(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldPerMajorTradePartner(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23497e0
bool AdjustCityYieldPerMajorTradePartner::Remove(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldPerMajorTradePartner(m_YieldType, m_Amount * GameCore::FixedPoint(-1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityYieldPerMajorTradePartner.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>> autoregAdjustCityYieldPerMajorTradePartner;
}
