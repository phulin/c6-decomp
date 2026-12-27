#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameEffects/Effects/AdjustUnitIgnoreCliffWalls.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitIgnoreCliffWalls.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358850
const char * AdjustUnitIgnoreCliffWalls::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_CLIFF_WALLS"; }

// Linux XP2 RVA 0x2358860
void AdjustUnitIgnoreCliffWalls::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358870
bool AdjustUnitIgnoreCliffWalls::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x23588d0
bool AdjustUnitIgnoreCliffWalls::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreCliffs(m_Ignore);
    return true;
}

// Linux XP2 RVA 0x23588f0
bool AdjustUnitIgnoreCliffWalls::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreCliffs(!m_Ignore);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitIgnoreCliffWalls.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>> autoregAdjustUnitIgnoreCliffWalls;
}
