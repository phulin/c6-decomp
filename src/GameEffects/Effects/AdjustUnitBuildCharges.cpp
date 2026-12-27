#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitBuildCharges.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitBuildCharges.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>> autoregAdjustUnitBuildCharges;
}
