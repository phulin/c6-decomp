#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5940
const char * AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_TERRAIN_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23d5950
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d5960
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    m_TerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), -1));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d5ab0
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Apply(GameEffects::PlayerReference object) {
    if (b_AffectsDestination)
        object->EditTrade().ChangeDestinationYieldPerTerrainForDomestic(m_YieldType, m_TerrainType, FixedPointT<8>(m_Amount));
    if (b_AffectsOrigin)
        object->EditTrade().ChangeOriginYieldPerTerrainForDomestic(m_YieldType, m_TerrainType, FixedPointT<8>(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d5b50
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Remove(GameEffects::PlayerReference object) {
    if (b_AffectsDestination)
        object->EditTrade().ChangeDestinationYieldPerTerrainForDomestic(m_YieldType, m_TerrainType, FixedPointT<8>(-m_Amount));
    if (b_AffectsOrigin)
        object->EditTrade().ChangeOriginYieldPerTerrainForDomestic(m_YieldType, m_TerrainType, FixedPointT<8>(-m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic>> autoregAdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic;
}
