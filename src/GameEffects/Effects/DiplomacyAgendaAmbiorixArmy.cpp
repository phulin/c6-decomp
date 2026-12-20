#include "GameEffects/Effects/DiplomacyAgendaAmbiorixArmy.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235fe10
const char* DiplomacyAgendaAmbiorixArmy::GetTypeName() { return "EFFECT_PLAYER_DIPLOMACY_AGENDA_COMPARE_ARMY_SIZE"; }

// Linux XP2 RVA 0x235fe20
void DiplomacyAgendaAmbiorixArmy::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235fe30
bool DiplomacyAgendaAmbiorixArmy::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_minUnitsNeeded = GameCore::FixedPoint::AsInt(args.GetNumericValue("MinUnitsNeeded", 5 * 256));
    m_deltaUnits = std::max(1, GameCore::FixedPoint::AsInt(args.GetNumericValue("DeltaUnits", 5 * 256)));
    m_maxSteps = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxSteps", 4 * 256));
    m_adjustPerStep = GameCore::FixedPoint::AsInt(args.GetNumericValue("AdjustPerStep", 4 * 256));
    return true;
}

// Linux XP2 RVA 0x235ffb0
bool DiplomacyAgendaAmbiorixArmy::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const int ours = GetOwner()->GetStats()->GetNumCombatUnits();
    if (m_deltaUnits <= 0) m_deltaUnits = 1;
    const int theirs = object->GetStats()->GetNumCombatUnits();
    int value = 0;
    if (ours >= m_minUnitsNeeded || theirs >= m_minUnitsNeeded) {
        const int steps = (theirs - ours) / m_deltaUnits;
        const int minimum = static_cast<int>(0u - m_maxSteps);
        value = static_cast<int>(unsigned(std::min(m_maxSteps, std::max(minimum, steps))) * m_adjustPerStep);
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2360050
bool DiplomacyAgendaAmbiorixArmy::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2360060
bool DiplomacyAgendaAmbiorixArmy::SupportsRemove() const { return false; }

// XP2 pending 0x2360070
void DiplomacyAgendaAmbiorixArmy::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2360070: push   rbx
    0x2360071: sub    rsp,0x10
    0x2360075: mov    rax,QWORD PTR [rcx]
    0x2360078: mov    QWORD PTR [rsp],rax
    0x236007c: mov    rax,QWORD PTR [rcx+0x8]
    0x2360080: mov    QWORD PTR [rsp+0x8],rax
    0x2360085: test   rax,rax
    0x2360088: je     2360093
    0x236008a: lock add QWORD PTR [rax+0x8],0x1
    0x2360093: mov    rcx,rsp
    0x2360096: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236009b: mov    rdi,rsp
    0x236009e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23600a3: add    rsp,0x10
    0x23600a7: pop    rbx
    0x23600a8: ret
    0x23600a9: mov    rbx,rax
    0x23600ac: mov    rdi,rsp
    0x23600af: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23600b4: mov    rdi,rbx
    0x23600b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2360070);
}

// Linux XP2 RVA 0x23600c0
const char * DiplomacyAgendaAmbiorixArmy::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (value < 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY_NEGATIVE";
    if (value > 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY_POSITIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY";
}

} // namespace GameEffects::Effects
