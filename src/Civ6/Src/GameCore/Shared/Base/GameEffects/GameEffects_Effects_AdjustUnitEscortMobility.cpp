#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitEscortMobility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>> autoregAdjustUnitEscortMobility;
}
