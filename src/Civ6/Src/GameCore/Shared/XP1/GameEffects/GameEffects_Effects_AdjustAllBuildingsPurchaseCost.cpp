#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustAllBuildingsPurchaseCost.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustAllBuildingsPurchaseCost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a17c0
const char * AdjustAllBuildingsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_BUILDINGS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23a17d0
void AdjustAllBuildingsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a17e0
bool AdjustAllBuildingsPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a1860
bool AdjustAllBuildingsPurchaseCost::Apply(GameEffects::CityReference object) {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(), end = buildings.end(); it != end; ++it) {
        const auto index = (*it)->GetCollectionIndex();
        if (index != static_cast<unsigned int>(-1))
            object->EditGold().ChangeBuildingCostModifier(GameCore::BuildingTypes(index), m_iAmount);
    }
    return true;
}

// Linux XP2 RVA 0x23a18e0
bool AdjustAllBuildingsPurchaseCost::Remove(GameEffects::CityReference object) {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(), end = buildings.end(); it != end; ++it) {
        const auto index = (*it)->GetCollectionIndex();
        if (index != static_cast<unsigned int>(-1)) {
            auto & gold = object->EditGold();
            gold.ChangeBuildingCostModifier(
                GameCore::BuildingTypes(index),
                static_cast<int>(0u - static_cast<unsigned int>(m_iAmount)));
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>> autoregAdjustAllBuildingsPurchaseCost;
}
