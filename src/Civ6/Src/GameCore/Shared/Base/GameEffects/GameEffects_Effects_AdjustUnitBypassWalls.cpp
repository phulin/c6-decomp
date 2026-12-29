#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitBypassWalls.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitBypassWalls.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355a40
const char * AdjustUnitBypassWalls::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_WALLS"; }

// Linux XP2 RVA 0x2355a50
void AdjustUnitBypassWalls::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355a60
bool AdjustUnitBypassWalls::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2355ac0
bool AdjustUnitBypassWalls::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetBypassWalls(m_Enable);
    return true;
}

// Linux XP2 RVA 0x2355ae0
bool AdjustUnitBypassWalls::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetBypassWalls(!m_Enable);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>> autoregAdjustUnitBypassWalls;
}
