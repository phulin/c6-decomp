#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational.h"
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
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5bf0
const char * AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_TERRAIN_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x23d5c00
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d5c10
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Initialize(const GameEffects::EffectParameters & parameters) {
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

// Linux XP2 RVA 0x23d5d60
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Apply(GameEffects::PlayerReference object) {
    if (b_AffectsDestination)
        object->EditTrade().ChangeDestinationYieldPerTerrainForInternational(
            m_YieldType, m_TerrainType, GameCore::FixedPoint(m_Amount));
    if (b_AffectsOrigin)
        object->EditTrade().ChangeOriginYieldPerTerrainForInternational(
            m_YieldType, m_TerrainType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d5e00
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Remove(GameEffects::PlayerReference object) {
    if (b_AffectsDestination)
        object->EditTrade().ChangeDestinationYieldPerTerrainForInternational(
            m_YieldType, m_TerrainType, GameCore::FixedPoint(-m_Amount));
    if (b_AffectsOrigin)
        object->EditTrade().ChangeOriginYieldPerTerrainForInternational(
            m_YieldType, m_TerrainType, GameCore::FixedPoint(-m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational>> autoregAdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational;
}
