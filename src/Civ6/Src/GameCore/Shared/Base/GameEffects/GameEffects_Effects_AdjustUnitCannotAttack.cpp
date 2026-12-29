#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitCannotAttack.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitCannotAttack.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355b10
const char * AdjustUnitCannotAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_CANNOT_ATTACK"; }

// Linux XP2 RVA 0x2355b20
void AdjustUnitCannotAttack::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355b30
bool AdjustUnitCannotAttack::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Disable = args.GetBooleanValue("Disable", false);
    return true;
}

// Linux XP2 RVA 0x2355b90
bool AdjustUnitCannotAttack::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetCannotAttack(m_Disable);
    return true;
}

// Linux XP2 RVA 0x2355bb0
bool AdjustUnitCannotAttack::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetCannotAttack(!m_Disable);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>> autoregAdjustUnitCannotAttack;
}
