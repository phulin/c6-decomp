#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23707f0
const char * PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_AND_BUILDINGS_CREATE_UNIT_WITH_ABILITY_BY_CLASS"; }

// Linux XP2 RVA 0x2370800
void PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("DistrictType")
        .IsRequired();
    info.Argument("UnitPromotionClass")
        .IsRequired();
    info.Argument("UnitAbilityType");
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370840
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_DistrictType = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_UnitPromotionClassTypes = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("UnitPromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), -1));
    m_UnitAbilityType = GameCore::UnitAbilityTypes(
        args.GetDefinitionIndex("UnitAbilityType", GameCore::Definitions::GetUnitAbilityDefinitions(), -1));
    if (int(m_DistrictType) != -1) {
        if (int(m_UnitPromotionClassTypes) != -1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2370930
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Apply(GameEffects::PlayerReference object) {
    object->EditDistricts().AddDistrictAndBuildingsCreateUnitWithAbilityByClass(m_UnitAbilityType, m_DistrictType, m_UnitPromotionClassTypes);
    return true;
}

// Linux XP2 RVA 0x2370960
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Remove(GameEffects::PlayerReference object) {
    object->EditDistricts().RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(m_UnitAbilityType, m_DistrictType, m_UnitPromotionClassTypes);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>> autoregPlayerDistrictAndBuildingsCreateUnitWithAbilityByClass;
}
