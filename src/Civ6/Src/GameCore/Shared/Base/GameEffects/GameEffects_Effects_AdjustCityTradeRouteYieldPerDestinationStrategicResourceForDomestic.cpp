#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23484b0
const char * AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_STRATEGIC_RESOURCE_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23484c0
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23484d0
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2348590
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Apply(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldPerDestinationStrategicResourceForDomestic(m_YieldType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23485e0
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Remove(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldPerDestinationStrategicResourceForDomestic(m_YieldType, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>> autoregAdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic;
}
