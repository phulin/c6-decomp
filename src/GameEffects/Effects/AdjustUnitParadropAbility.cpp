#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitParadropAbility.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitParadropAbility.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a95f0
const char * AdjustUnitParadropAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_PARADROP_ABILITY"; }

// Linux XP2 RVA 0x23a9600
void AdjustUnitParadropAbility::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9610
bool AdjustUnitParadropAbility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_CanParadrop = args.GetBooleanValue("CanDrop", false);
    return true;
}

// Linux XP2 RVA 0x23a9670
bool AdjustUnitParadropAbility::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetCanParadrop(m_CanParadrop);
    return true;
}

// Linux XP2 RVA 0x23a9690
bool AdjustUnitParadropAbility::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetCanParadrop(!m_CanParadrop);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitParadropAbility.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>> autoregAdjustUnitParadropAbility;
}
