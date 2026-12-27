#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameEffects/Effects/AdjustUnitIgnoreShores.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitIgnoreShores.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358b30
const char * AdjustUnitIgnoreShores::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_SHORES"; }

// Linux XP2 RVA 0x2358b40
void AdjustUnitIgnoreShores::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358b50
bool AdjustUnitIgnoreShores::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x2358bb0
bool AdjustUnitIgnoreShores::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreShores(m_Ignore);
    return true;
}

// Linux XP2 RVA 0x2358bd0
bool AdjustUnitIgnoreShores::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreShores(!m_Ignore);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitIgnoreShores.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>> autoregAdjustUnitIgnoreShores;
}
