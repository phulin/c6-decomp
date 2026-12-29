#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitAntiAirStrength.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitAntiAirStrength.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d77b0
const char * AdjustUnitAntiAirStrength::GetTypeName() { return "EFFECT_ADJUST_UNIT_ANTI_AIR_STRENGTH"; }

// Linux XP2 RVA 0x23d77c0
void AdjustUnitAntiAirStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d77d0
bool AdjustUnitAntiAirStrength::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d7850
bool AdjustUnitAntiAirStrength::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeAntiAirStrengthModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7870
bool AdjustUnitAntiAirStrength::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeAntiAirStrengthModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>> autoregAdjustUnitAntiAirStrength;
}
