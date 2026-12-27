#include "FixedPointT.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustBuildingYieldModifier.hpp"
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
#include "au/GameEffects/Effects/AdjustBuildingYieldModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2345690
const char * AdjustBuildingYieldModifier::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23456a0
void AdjustBuildingYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23456b0
bool AdjustBuildingYieldModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Building = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType",
        GameCore::Definitions::GetBuildingDefinitions(), -1));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return int(m_Building) != -1 && int(m_Yield) != -1;
}

// Linux XP2 RVA 0x23457b0
bool AdjustBuildingYieldModifier::Apply(GameEffects::CityReference object) {
    object->EditBuildings().ChangeYieldModifier(m_Building, m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23457e0
bool AdjustBuildingYieldModifier::Remove(GameEffects::CityReference object) {
    object->EditBuildings().ChangeYieldModifier(m_Building, m_Yield, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBuildingYieldModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>> autoregAdjustBuildingYieldModifier;
}
