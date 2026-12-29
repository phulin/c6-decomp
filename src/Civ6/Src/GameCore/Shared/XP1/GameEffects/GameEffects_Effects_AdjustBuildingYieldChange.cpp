#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustBuildingYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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
        auto & buildings = object->EditBuildings();
        if (m_bCityStatesOnly)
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>> autoregAdjustBuildingYieldChange;
}
