#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitClearTerrainStartMovement.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitClearTerrainStartMovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355be0
const char * AdjustUnitClearTerrainStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_CLEAR_TERRAIN_START_MOVEMENT"; }

// Linux XP2 RVA 0x2355bf0
void AdjustUnitClearTerrainStartMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355c00
bool AdjustUnitClearTerrainStartMovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2355c80
bool AdjustUnitClearTerrainStartMovement::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeClearTerrainStartMovement(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2355ca0
bool AdjustUnitClearTerrainStartMovement::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeClearTerrainStartMovement(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitClearTerrainStartMovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>> autoregAdjustUnitClearTerrainStartMovement;
}
