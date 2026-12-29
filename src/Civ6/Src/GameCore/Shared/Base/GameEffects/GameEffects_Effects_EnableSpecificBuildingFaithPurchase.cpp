#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_EnableSpecificBuildingFaithPurchase.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/EnableSpecificBuildingFaithPurchase.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23695d0
const char * EnableSpecificBuildingFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_SPECIFIC_BUILDING_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x23695e0
void EnableSpecificBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23695f0
bool EnableSpecificBuildingFaithPurchase::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto & buildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_eBuilding = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", buildingDefinitions, UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2369670
bool EnableSpecificBuildingFaithPurchase::Apply(GameEffects::CityReference object) {
    object->EditGold().SetBuildingFaithPurchaseEnabled(m_eBuilding, true);
    return true;
}

// Linux XP2 RVA 0x2369690
bool EnableSpecificBuildingFaithPurchase::Remove(GameEffects::CityReference object) {
    object->EditGold().SetBuildingFaithPurchaseEnabled(m_eBuilding, false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>> autoregEnableSpecificBuildingFaithPurchase;
}
