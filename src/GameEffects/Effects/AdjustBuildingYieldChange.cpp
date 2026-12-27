#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustBuildingYieldChange.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustBuildingYieldChange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2010
const char * AdjustBuildingYieldChange::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_CHANGE"; }

// Linux XP2 RVA 0x23a2020
void AdjustBuildingYieldChange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2030
bool AdjustBuildingYieldChange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Building = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType",
        GameCore::Definitions::GetBuildingDefinitions(), -1));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    m_bCityStatesOnly = args.GetBooleanValue("CityStatesOnly", false);
    return true;
}

// Linux XP2 RVA 0x23a2150
bool AdjustBuildingYieldChange::Apply(GameEffects::CityReference object) {
    m_Building = GameCore::Context::Globals::GetPlayer(object->GetOwner())
        .GetCities().GetBuildBuilding(m_Building);
    if (m_Building != GameCore::BuildingTypes(-1)) {
        const bool cityStatesOnly = m_bCityStatesOnly;
        auto & buildings = object->EditBuildings();
        if (cityStatesOnly)
            buildings.ChangeYieldChangeCityStates(m_Building, m_Yield, m_Amount);
        else
            buildings.ChangeYieldChange(m_Building, m_Yield, m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a21c0
bool AdjustBuildingYieldChange::Remove(GameEffects::CityReference object) {
    m_Building = GameCore::Context::Globals::GetPlayer(object->GetOwner())
        .GetCities().GetBuildBuilding(m_Building);
    if (m_Building != GameCore::BuildingTypes(-1)) {
        const bool cityStatesOnly = m_bCityStatesOnly;
        auto & buildings = object->EditBuildings();
        const int amount = static_cast<int>(0u - static_cast<unsigned int>(m_Amount));
        if (cityStatesOnly)
            buildings.ChangeYieldChangeCityStates(m_Building, m_Yield, amount);
        else
            buildings.ChangeYieldChange(m_Building, m_Yield, amount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBuildingYieldChange.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>> autoregAdjustBuildingYieldChange;
}
