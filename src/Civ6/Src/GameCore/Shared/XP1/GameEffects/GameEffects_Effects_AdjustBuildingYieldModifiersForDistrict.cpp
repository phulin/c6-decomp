#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustBuildingYieldModifiersForDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustBuildingYieldModifiersForDistrict.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2230
const char * AdjustBuildingYieldModifiersForDistrict::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT"; }

// Linux XP2 RVA 0x23a2240
void AdjustBuildingYieldModifiersForDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2250
bool AdjustBuildingYieldModifiersForDistrict::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_District = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType",
        GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return int(m_District) != -1 && int(m_Yield) != -1;
}

// Linux XP2 RVA 0x23a2350
bool AdjustBuildingYieldModifiersForDistrict::Apply(GameEffects::CityReference object) {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    auto building = buildings.begin();
    const auto end = buildings.end();
    for (; building != end; ++building) {
        const auto * definition = *building;
        if (!definition->GetPrereqDistrict()) continue;
        if (definition->GetPrereqDistrictReference()->GetCollectionIndex() != static_cast<uint32>(m_District))
            continue;

        const auto buildingType = static_cast<GameCore::BuildingTypes>(definition->GetCollectionIndex());
        if (buildingType == GameCore::BuildingTypes(-1)) continue;
        object->EditBuildings().ChangeYieldModifier(buildingType, m_Yield, m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a2400
bool AdjustBuildingYieldModifiersForDistrict::Remove(GameEffects::CityReference object) {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    auto building = buildings.begin();
    const auto end = buildings.end();
    for (; building != end; ++building) {
        const auto * definition = *building;
        if (!definition->GetPrereqDistrict()) continue;
        if (definition->GetPrereqDistrictReference()->GetCollectionIndex() != static_cast<uint32>(m_District))
            continue;

        const auto buildingType = static_cast<GameCore::BuildingTypes>(definition->GetCollectionIndex());
        if (buildingType == GameCore::BuildingTypes(-1)) continue;
        object->EditBuildings().ChangeYieldModifier(buildingType, m_Yield, static_cast<int>(0u - m_Amount));
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>> autoregAdjustBuildingYieldModifiersForDistrict;
}
