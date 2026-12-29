#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitNumAttacks.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitNumAttacks.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359de0
const char * AdjustUnitNumAttacks::GetTypeName() { return "EFFECT_ADJUST_UNIT_NUM_ATTACKS"; }

// Linux XP2 RVA 0x2359df0
void AdjustUnitNumAttacks::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359e00
bool AdjustUnitNumAttacks::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iNumAttacks = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2359e80
bool AdjustUnitNumAttacks::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeBonusAttacks(m_iNumAttacks);
    return true;
}

// Linux XP2 RVA 0x2359ea0
bool AdjustUnitNumAttacks::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeBonusAttacks(static_cast<int>(0u - m_iNumAttacks));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>> autoregAdjustUnitNumAttacks;
}
