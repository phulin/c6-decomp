#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitBuildCharges.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitBuildCharges.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23557d0
void AdjustUnitBuildCharges::AttachModifier(int) {
    auto * owner = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    if (owner && owner->EditPlayer())
        owner->EditPlayer()->EditUnits().ChangeExtraBuildCharges(m_UnitTypeIndex, m_Amount);
}

// Linux XP2 RVA 0x2355830
void AdjustUnitBuildCharges::DetachModifier(int) {
    auto * owner = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    if (owner && owner->EditPlayer())
        owner->EditPlayer()->EditUnits().ChangeExtraBuildCharges(
            m_UnitTypeIndex, static_cast<int>(0u - m_Amount));
}

// Linux XP2 RVA 0x2355890
const char * AdjustUnitBuildCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_BUILD_CHARGES"; }

// Linux XP2 RVA 0x23558a0
void AdjustUnitBuildCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355690
bool AdjustUnitBuildCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_UnitTypeIndex = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    if (m_UnitTypeIndex == GameCore::UnitTypes(-1)) {
        if (const auto* builder = GameCore::Definitions::GetUnitDefinitions().Find(0x11d57532))
            m_UnitTypeIndex = GameCore::UnitTypes(builder->GetCollectionIndex());
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>> autoregAdjustUnitBuildCharges;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23558b0
bool AdjustUnitBuildCharges::Apply(GameEffects::UnitReference object) {
    object->ChangeBuildCharges(m_Amount);
    if (object->GetBuildCharges() == 0 && object->GetCombat(true) == 0)
        GameCore::Unit::Manager::Edit().Kill(object, true, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x2355900
bool AdjustUnitBuildCharges::Remove(GameEffects::UnitReference object) {
    object->ChangeBuildCharges(-m_Amount);
    if (object->GetBuildCharges() == 0 && object->GetCombat(true) == 0)
        GameCore::Unit::Manager::Edit().Kill(object, true, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

} // namespace GameEffects::Effects
