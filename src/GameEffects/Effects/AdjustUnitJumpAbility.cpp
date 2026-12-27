#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitJumpAbility.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitJumpAbility.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8210
const char * AdjustUnitJumpAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_JUMP_ABILITY"; }

// Linux XP2 RVA 0x23d8220
void AdjustUnitJumpAbility::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8230
bool AdjustUnitJumpAbility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iJumpRange = args.GetNumericValue("Range", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d82b0
bool AdjustUnitJumpAbility::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetJumpRange(m_iJumpRange);
    return true;
}

// Linux XP2 RVA 0x23d82d0
bool AdjustUnitJumpAbility::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetJumpRange(!m_iJumpRange);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitJumpAbility.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>> autoregAdjustUnitJumpAbility;
}
