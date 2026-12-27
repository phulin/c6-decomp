#include "GameCore/City/Gold.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/EnableBuildingFaithPurchase.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/EnableBuildingFaithPurchase.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>> autoregEnableBuildingFaithPurchase;
}
