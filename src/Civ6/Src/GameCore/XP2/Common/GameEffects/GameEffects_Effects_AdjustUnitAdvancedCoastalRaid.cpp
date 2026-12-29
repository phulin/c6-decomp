#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitAdvancedCoastalRaid.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitAdvancedCoastalRaid.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d75f0
const char * AdjustUnitAdvancedCoastalRaid::GetTypeName() { return "EFFECT_ADJUST_UNIT_ADVANCED_COASTAL_RAID"; }

// Linux XP2 RVA 0x23d7600
void AdjustUnitAdvancedCoastalRaid::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d7610
bool AdjustUnitAdvancedCoastalRaid::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_UseAdvancedCoastalRaid = args.GetBooleanValue("UseAdvancedCoastalRaid", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>> autoregAdjustUnitAdvancedCoastalRaid;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7670
bool AdjustUnitAdvancedCoastalRaid::Apply(GameEffects::UnitReference object) {
    const bool useAdvancedCoastalRaid = m_UseAdvancedCoastalRaid;
    auto& modifiers = object->EditCombatModifiers();
    if (useAdvancedCoastalRaid) modifiers.ChangeAdvancedCoastalRaid(1);
    else modifiers.ChangeAdvancedCoastalRaid(-1);
    return true;
}

// Linux XP2 RVA 0x23d76a0
bool AdjustUnitAdvancedCoastalRaid::Remove(GameEffects::UnitReference object) {
    const bool useAdvancedCoastalRaid = m_UseAdvancedCoastalRaid;
    auto& modifiers = object->EditCombatModifiers();
    if (useAdvancedCoastalRaid) modifiers.ChangeAdvancedCoastalRaid(-1);
    else modifiers.ChangeAdvancedCoastalRaid(1);
    return true;
}

} // namespace GameEffects::Effects
