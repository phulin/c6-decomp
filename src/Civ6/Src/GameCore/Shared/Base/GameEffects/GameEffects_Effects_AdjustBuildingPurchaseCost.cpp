#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustBuildingPurchaseCost.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustBuildingPurchaseCost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2345400
const char * AdjustBuildingPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_BUILDING_PURCHASE_COST"; }

// Linux XP2 RVA 0x2345410
void AdjustBuildingPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2345420
bool AdjustBuildingPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eBuildingType = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23454f0
bool AdjustBuildingPurchaseCost::Apply(GameEffects::CityReference object) {
    if (object->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
        const auto building = GameCore::Context::Globals::GetPlayer(object->GetOwner())
                                  .GetCities().GetBuildBuilding(m_eBuildingType);
        if (building != GameCore::BuildingTypes::NO_BUILDING)
            object->EditGold().ChangeBuildingCostModifier(building, m_iAmount);
    }
    return true;
}

// Linux XP2 RVA 0x2345550
bool AdjustBuildingPurchaseCost::Remove(GameEffects::CityReference object) {
    if (object->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
        const auto building = GameCore::Context::Globals::GetPlayer(object->GetOwner())
                                  .GetCities().GetBuildBuilding(m_eBuildingType);
        if (building != GameCore::BuildingTypes::NO_BUILDING)
            object->EditGold().ChangeBuildingCostModifier(
                building, static_cast<int>(0u - static_cast<unsigned int>(m_iAmount)));
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>> autoregAdjustBuildingPurchaseCost;
}
