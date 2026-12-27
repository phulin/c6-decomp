#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitEnemyTerritoryStartMovement.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitEnemyTerritoryStartMovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7d70
const char * AdjustUnitEnemyTerritoryStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENEMY_TERRITORY_START_MOVEMENT"; }

// Linux XP2 RVA 0x23d7d80
void AdjustUnitEnemyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d7d90
bool AdjustUnitEnemyTerritoryStartMovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d7e10
bool AdjustUnitEnemyTerritoryStartMovement::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeEnemyTerritoryStartMovement(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7e30
bool AdjustUnitEnemyTerritoryStartMovement::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeEnemyTerritoryStartMovement(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitEnemyTerritoryStartMovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>> autoregAdjustUnitEnemyTerritoryStartMovement;
}
