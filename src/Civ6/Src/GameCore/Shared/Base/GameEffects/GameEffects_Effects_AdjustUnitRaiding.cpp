#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitRaiding.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitRaiding.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ae40
const char * AdjustUnitRaiding::GetTypeName() { return "EFFECT_ADJUST_UNIT_RAIDING"; }

// Linux XP2 RVA 0x235ae50
void AdjustUnitRaiding::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235ae60
bool AdjustUnitRaiding::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bCanRaid = args.GetBooleanValue("CanRaid", false);
    m_iRaidBonus = args.GetNumericValue("Bonus", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>> autoregAdjustUnitRaiding;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235af10
bool AdjustUnitRaiding::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetConductRaid(m_bCanRaid);
    object->EditCombatModifiers().ChangeRaidBonus(m_iRaidBonus);
    return true;
}

// Linux XP2 RVA 0x235af50
bool AdjustUnitRaiding::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetConductRaid(!m_bCanRaid);
    object->EditCombatModifiers().ChangeRaidBonus(-m_iRaidBonus);
    return true;
}

} // namespace GameEffects::Effects
