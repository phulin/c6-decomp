#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>> autoregPlayerDistrictAndBuildingsCreateUnitWithAbilityByClass;
}
