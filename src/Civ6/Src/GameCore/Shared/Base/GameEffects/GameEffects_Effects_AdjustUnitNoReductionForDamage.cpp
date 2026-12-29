#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitNoReductionForDamage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitNoReductionForDamage.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359d00
const char * AdjustUnitNoReductionForDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_NO_REDUCTION_DAMAGE"; }

// Linux XP2 RVA 0x2359d10
void AdjustUnitNoReductionForDamage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359d20
bool AdjustUnitNoReductionForDamage::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bNoReduction = args.GetBooleanValue("NoReduction", true);
    return true;
}

// Linux XP2 RVA 0x2359d90
bool AdjustUnitNoReductionForDamage::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetNoReductionForDamage(m_bNoReduction);
    return true;
}

// Linux XP2 RVA 0x2359db0
bool AdjustUnitNoReductionForDamage::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetNoReductionForDamage(!m_bNoReduction);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>> autoregAdjustUnitNoReductionForDamage;
}
