#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitIgnoreCliffWalls.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>> autoregAdjustUnitIgnoreCliffWalls;
}
