#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitMovement.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitMovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359990
const char * AdjustUnitMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_MOVEMENT"; }

// Linux XP2 RVA 0x23599a0
void AdjustUnitMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23599b0
bool AdjustUnitMovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2359a30
bool AdjustUnitMovement::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeExtraMoves(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2359a50
bool AdjustUnitMovement::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeExtraMoves(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitMovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>> autoregAdjustUnitMovement;
}
