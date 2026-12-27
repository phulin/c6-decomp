#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitDamage.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/Effects/AssignCityProperty.hpp"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitDamage.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23569a0
const char * AdjustUnitDamage::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_DAMAGE";
}

// Linux XP2 RVA 0x23569b0
void AdjustUnitDamage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23569c0
bool AdjustUnitDamage::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args{parameters};
    m_iDamageAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2356a40
bool AdjustUnitDamage::Apply(GameEffects::UnitReference object) {
    GameCore::Unit::Manager::Edit().ChangeDamage(
        object, m_iDamageAmount, static_cast<GameCore::PlayerTypes>(-1));
    return true;
}

// Linux XP2 RVA 0x2356a70
bool AdjustUnitDamage::Remove(GameEffects::UnitReference object) {
    GameCore::Unit::Manager::Edit().ChangeDamage(
        object, 0 - m_iDamageAmount, static_cast<GameCore::PlayerTypes>(-1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitDamage.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>> autoregAdjustUnitDamage;
}
