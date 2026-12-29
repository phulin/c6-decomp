#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitHolyCitiesCombatModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitHolyCitiesCombatModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358770
const char * AdjustUnitHolyCitiesCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_HOLY_CITIES_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2358780
void AdjustUnitHolyCitiesCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358790
bool AdjustUnitHolyCitiesCombatModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2358810
bool AdjustUnitHolyCitiesCombatModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberHolyCitiesCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2358830
bool AdjustUnitHolyCitiesCombatModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberHolyCitiesCombatModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>> autoregAdjustUnitHolyCitiesCombatModifier;
}
