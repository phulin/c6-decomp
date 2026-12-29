#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitBypassCombatUnit.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitBypassCombatUnit.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355950
const char * AdjustUnitBypassCombatUnit::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_COMBAT_UNIT"; }

// Linux XP2 RVA 0x2355960
void AdjustUnitBypassCombatUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355970
bool AdjustUnitBypassCombatUnit::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Bypass = args.GetBooleanValue("Bypass", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>> autoregAdjustUnitBypassCombatUnit;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23559e0
bool AdjustUnitBypassCombatUnit::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetBypassCombatUnits(m_Bypass != 0);
    return true;
}

// Linux XP2 RVA 0x2355a10
bool AdjustUnitBypassCombatUnit::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetBypassCombatUnits(m_Bypass == 0);
    return true;
}

} // namespace GameEffects::Effects
