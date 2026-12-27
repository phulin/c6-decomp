#include "GameCore/City/Gold.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/EnableSpecificBuildingFaithPurchase.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/EnableSpecificBuildingFaithPurchase.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>> autoregEnableSpecificBuildingFaithPurchase;
}
