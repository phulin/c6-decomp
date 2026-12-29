#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitDiploVizCombatModifier.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitDiploVizCombatModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9200
const char * AdjustUnitDiploVizCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIPLO_VISIBILITY_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x23a9210
void AdjustUnitDiploVizCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9220
bool AdjustUnitDiploVizCombatModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_bDeltaWithOpponent = args.GetBooleanValue("DeltaWithOpponent", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>> autoregAdjustUnitDiploVizCombatModifier;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a92d0
bool AdjustUnitDiploVizCombatModifier::Apply(GameEffects::UnitReference object) {
    if (m_bDeltaWithOpponent) object->EditCombatModifiers().ChangeHigherDiploVizCombatModifier(m_iAmount);
    else object->EditCombatModifiers().ChangeEachDiploVizCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a9310
bool AdjustUnitDiploVizCombatModifier::Remove(GameEffects::UnitReference object) {
    if (m_bDeltaWithOpponent) object->EditCombatModifiers().ChangeHigherDiploVizCombatModifier(-m_iAmount);
    else object->EditCombatModifiers().ChangeEachDiploVizCombatModifier(-m_iAmount);
    return true;
}

} // namespace GameEffects::Effects
