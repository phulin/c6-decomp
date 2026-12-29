#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_EnableBuildingFaithPurchase.h"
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
#include "au/GameEffects/Effects/EnableBuildingFaithPurchase.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23694f0
const char * EnableBuildingFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_BUILDING_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x2369500
void EnableBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369510
bool EnableBuildingFaithPurchase::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
    ArgumentProcessor args(parameters);
    m_eDistrict = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType", districts, -1));
    return true;
}

// Linux XP2 RVA 0x2369590
bool EnableBuildingFaithPurchase::Apply(GameEffects::CityReference object) {
    object->EditGold().SetBuildingFaithPurchaseByDistrict(m_eDistrict, true);
    return true;
}

// Linux XP2 RVA 0x23695b0
bool EnableBuildingFaithPurchase::Remove(GameEffects::CityReference object) {
    object->EditGold().SetBuildingFaithPurchaseByDistrict(m_eDistrict, false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>> autoregEnableBuildingFaithPurchase;
}
