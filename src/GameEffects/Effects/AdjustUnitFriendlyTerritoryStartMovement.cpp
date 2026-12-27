#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitFriendlyTerritoryStartMovement.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitFriendlyTerritoryStartMovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357ad0
const char * AdjustUnitFriendlyTerritoryStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_START_MOVEMENT"; }

// Linux XP2 RVA 0x2357ae0
void AdjustUnitFriendlyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357af0
bool AdjustUnitFriendlyTerritoryStartMovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2357b70
bool AdjustUnitFriendlyTerritoryStartMovement::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeFriendlyTerritoryStartMovement(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2357b90
bool AdjustUnitFriendlyTerritoryStartMovement::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeFriendlyTerritoryStartMovement(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitFriendlyTerritoryStartMovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>> autoregAdjustUnitFriendlyTerritoryStartMovement;
}
