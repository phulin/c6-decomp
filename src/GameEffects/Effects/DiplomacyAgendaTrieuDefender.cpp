#include "GameEffects/Effects/DiplomacyAgendaTrieuDefender.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2364e40
const char* DiplomacyAgendaTrieuDefender::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_TRIEU_DEFENDER"; }

// Linux XP2 RVA 0x2364e50
void DiplomacyAgendaTrieuDefender::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2364e60
bool DiplomacyAgendaTrieuDefender::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_maxBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxBonus", 8 * 256));
    m_maxPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxPenalty", 12 * 256));
    m_incrementPeace = GameCore::FixedPoint::AsInt(args.GetNumericValue("IncrementPeace", 10 * 256));
    m_incrementWar = GameCore::FixedPoint::AsInt(args.GetNumericValue("IncrementWar", 5 * 256));
    return true;
}

// Linux XP2 RVA 0x2364fd0
const char * DiplomacyAgendaTrieuDefender::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    return value >= 0 ? "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRIEU_DEFENDER_POSITIVE"
                      : "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRIEU_DEFENDER_NEGATIVE";
}

// XP2 pending 0x2365000
int DiplomacyAgendaTrieuDefender::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    /* XP2 assembly
    0x2365000: xor    eax,eax
    0x2365002: ret
    */
    xp2::unimplemented(0x2365000);
}

// Linux XP2 RVA 0x2365010
bool DiplomacyAgendaTrieuDefender::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const int other = object->GetID();
    const bool war = object->game->turn_state(other).IsAlive() &&
        Context().relations.IsAtWar(GetOwner()->GetID(), other);
    SetMaxValue(war ? static_cast<int>(0u - m_maxPenalty) : m_maxBonus);
    SetInitialValue(war ? -1 : 1);
    SetIncrementValue(war ? -1 : 1);
    SetIncrementTurns(war ? m_incrementWar : m_incrementPeace);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23650d0
bool DiplomacyAgendaTrieuDefender::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23650e0
bool DiplomacyAgendaTrieuDefender::SupportsRemove() const { return false; }

// XP2 pending 0x23650f0
void DiplomacyAgendaTrieuDefender::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23650f0: push   rbx
    0x23650f1: sub    rsp,0x10
    0x23650f5: mov    rax,QWORD PTR [rcx]
    0x23650f8: mov    QWORD PTR [rsp],rax
    0x23650fc: mov    rax,QWORD PTR [rcx+0x8]
    0x2365100: mov    QWORD PTR [rsp+0x8],rax
    0x2365105: test   rax,rax
    0x2365108: je     2365113
    0x236510a: lock add QWORD PTR [rax+0x8],0x1
    0x2365113: mov    rcx,rsp
    0x2365116: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236511b: mov    rdi,rsp
    0x236511e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365123: add    rsp,0x10
    0x2365127: pop    rbx
    0x2365128: ret
    0x2365129: mov    rbx,rax
    0x236512c: mov    rdi,rsp
    0x236512f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365134: mov    rdi,rbx
    0x2365137: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23650f0);
}

} // namespace GameEffects::Effects
