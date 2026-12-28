#include "FixedPointT.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/CityAdjustBuildingFeatureYieldChange.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/CityAdjustBuildingFeatureYieldChange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235e940
const char * CityAdjustBuildingFeatureYieldChange::GetTypeName() { return "EFFECT_ADJUST_BUILDING_FEATURE_YIELD_CHANGE"; }

// Linux XP2 RVA 0x235e950
void CityAdjustBuildingFeatureYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("FeatureType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_FEATURE")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

// Linux XP2 RVA 0x235e9f0
bool CityAdjustBuildingFeatureYieldChange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eFeatureType = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    m_eYieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235eae0
bool CityAdjustBuildingFeatureYieldChange::Apply(GameEffects::CityReference object) {
    object->EditBuildings().ChangeYieldChangeFromFeature(m_eFeatureType, m_eYieldType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x235eb10
bool CityAdjustBuildingFeatureYieldChange::Remove(GameEffects::CityReference object) {
    object->EditBuildings().ChangeYieldChangeFromFeature(m_eFeatureType, m_eYieldType, static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/CityAdjustBuildingFeatureYieldChange.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>> autoregCityAdjustBuildingFeatureYieldChange;
}
