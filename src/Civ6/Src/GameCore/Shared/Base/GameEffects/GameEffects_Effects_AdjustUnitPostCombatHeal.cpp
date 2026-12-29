#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitPostCombatHeal.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitPostCombatHeal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a130
const char * AdjustUnitPostCombatHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_POST_COMBAT_HEAL"; }

// Linux XP2 RVA 0x235a140
void AdjustUnitPostCombatHeal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235a150
bool AdjustUnitPostCombatHeal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iHealAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235a1d0
bool AdjustUnitPostCombatHeal::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePostCombatHeal(m_iHealAmount);
    return true;
}

// Linux XP2 RVA 0x235a1f0
bool AdjustUnitPostCombatHeal::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePostCombatHeal(static_cast<int>(0u - m_iHealAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>> autoregAdjustUnitPostCombatHeal;
}
