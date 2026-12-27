#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameEffects/Effects/AdjustUnitEscortMobility.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitEscortMobility.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357220
const char * AdjustUnitEscortMobility::GetTypeName() { return "EFFECT_ADJUST_UNIT_ESCORT_MOBILITY"; }

// Linux XP2 RVA 0x2357230
void AdjustUnitEscortMobility::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357240
bool AdjustUnitEscortMobility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bEscortMobility = args.GetBooleanValue("EscortMobility", false);
    return true;
}

// Linux XP2 RVA 0x23572a0
bool AdjustUnitEscortMobility::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetEscortMobility(m_bEscortMobility);
    return true;
}

// Linux XP2 RVA 0x23572c0
bool AdjustUnitEscortMobility::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetEscortMobility(!m_bEscortMobility);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitEscortMobility.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>> autoregAdjustUnitEscortMobility;
}
