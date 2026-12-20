#include "GameEffects/Effects/DiplomacyAgendaShortLifeGlory.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Requirements/Relation.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ac340
const char* DiplomacyAgendaShortLifeGlory::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_SHORT_LIFE_GLORY"; }

// Linux XP2 RVA 0x23ac350
void DiplomacyAgendaShortLifeGlory::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ac360
const char * DiplomacyAgendaShortLifeGlory::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    return value > 0 ? "LOC_DIPLO_MODIFIER_SHORT_LIFE_GLORY_AT_WAR"
                      : "LOC_DIPLO_MODIFIER_SHORT_LIFE_GLORY_NOT_AT_WAR";
}

// Linux XP2 RVA 0x23ac390
bool DiplomacyAgendaShortLifeGlory::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_iMajorWarBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("MajorWarBonus", 5 * 256));
    m_iEachWarDeclaredBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("EachWarDeclaredBonus", 1 * 256));
    m_iMaxWarDeclaredBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxWarDeclaredBonus", 5 * 256));
    m_iNotAtWarPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("NotAtWarPenalty", -3 * 256));
    m_iSinceWarPenaltyTurns = GameCore::FixedPoint::AsInt(args.GetNumericValue("SinceWarPenaltyTurns", 20 * 256));
    return true;
}

// Linux XP2 RVA 0x23ac550
bool DiplomacyAgendaShortLifeGlory::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const auto* diplomacy = object->GetDiplomacy();
        const Simulation::Requirements::RelationQueries queries{
            Context().relations, Context().turn, manager.GetAliveMajors(),
            [&](int id) { return object->game->turn_state(id).IsAlive(); }};
        if (queries.IsAtWarWithAnyMajorCiv(object->GetID())) {
            // XP2 adds the capped count directly, irrespective of EachWarDeclaredBonus.
            value = static_cast<int>(unsigned(m_iMajorWarBonus) +
                std::min(diplomacy->GetNumWarsDeclared(), m_iMaxWarDeclaredBonus));
        } else {
            value = m_iNotAtWarPenalty;
            const int last = std::max(diplomacy->GetTurnLastWarInitiated(), diplomacy->GetTurnLastWarReceived());
            const int elapsed = static_cast<int>(unsigned(Context().turn) - last);
            if (m_iSinceWarPenaltyTurns > 0)
                value = static_cast<int>(unsigned(value) - elapsed / m_iSinceWarPenaltyTurns);
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23ac620
bool DiplomacyAgendaShortLifeGlory::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23ac630
bool DiplomacyAgendaShortLifeGlory::SupportsRemove() const { return false; }

// XP2 pending 0x23ac640
void DiplomacyAgendaShortLifeGlory::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23ac640: push   r14
    0x23ac642: push   rbx
    0x23ac643: sub    rsp,0x18
    0x23ac647: mov    r14,rsi
    0x23ac64a: mov    rbx,rdi
    0x23ac64d: mov    rax,QWORD PTR [rcx]
    0x23ac650: mov    QWORD PTR [rsp+0x8],rax
    0x23ac655: mov    rax,QWORD PTR [rcx+0x8]
    0x23ac659: mov    QWORD PTR [rsp+0x10],rax
    0x23ac65e: test   rax,rax
    0x23ac661: je     23ac66c
    0x23ac663: lock add QWORD PTR [rax+0x8],0x1
    0x23ac66c: lea    rcx,[rsp+0x8]
    0x23ac671: mov    rdi,rbx
    0x23ac674: mov    rsi,r14
    0x23ac677: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23ac67c: lea    rdi,[rsp+0x8]
    0x23ac681: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ac686: mov    esi,DWORD PTR [rbx+0x78]
    0x23ac689: mov    rdi,r14
    0x23ac68c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac691: mov    esi,DWORD PTR [rbx+0x7c]
    0x23ac694: mov    rdi,rax
    0x23ac697: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac69c: mov    esi,DWORD PTR [rbx+0x80]
    0x23ac6a2: mov    rdi,rax
    0x23ac6a5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac6aa: mov    esi,DWORD PTR [rbx+0x84]
    0x23ac6b0: mov    rdi,rax
    0x23ac6b3: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac6b8: mov    esi,DWORD PTR [rbx+0x88]
    0x23ac6be: mov    rdi,rax
    0x23ac6c1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23ac6c6: mov    rdi,r14
    0x23ac6c9: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac6ce: lea    esi,[rax-0x4]
    0x23ac6d1: lea    rdx,[rip+0xaf2c02]        # 2e9f2da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9baa>
    0x23ac6d8: mov    rdi,r14
    0x23ac6db: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac6e0: mov    rdi,r14
    0x23ac6e3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac6e8: lea    esi,[rax-0x3]
    0x23ac6eb: lea    rdx,[rip+0xaf2bf6]        # 2e9f2e8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9bb8>
    0x23ac6f2: mov    rdi,r14
    0x23ac6f5: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac6fa: mov    rdi,r14
    0x23ac6fd: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac702: lea    esi,[rax-0x2]
    0x23ac705: lea    rdx,[rip+0xaf2bf1]        # 2e9f2fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9bcd>
    0x23ac70c: mov    rdi,r14
    0x23ac70f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac714: mov    rdi,r14
    0x23ac717: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac71c: lea    esi,[rax-0x1]
    0x23ac71f: lea    rdx,[rip+0xaf2beb]        # 2e9f311 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9be1>
    0x23ac726: mov    rdi,r14
    0x23ac729: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac72e: mov    rdi,r14
    0x23ac731: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23ac736: lea    rdx,[rip+0xaf2be4]        # 2e9f321 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9bf1>
    0x23ac73d: mov    rdi,r14
    0x23ac740: mov    esi,eax
    0x23ac742: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23ac747: add    rsp,0x18
    0x23ac74b: pop    rbx
    0x23ac74c: pop    r14
    0x23ac74e: ret
    0x23ac74f: mov    rbx,rax
    0x23ac752: lea    rdi,[rsp+0x8]
    0x23ac757: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ac75c: mov    rdi,rbx
    0x23ac75f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ac640);
}

} // namespace GameEffects::Effects
