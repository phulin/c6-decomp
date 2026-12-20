#include "GameEffects/Effects/DiplomacyAgendaQueenNile.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2364970
const char* DiplomacyAgendaQueenNile::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_QUEEN_OF_NILE"; }

// Linux XP2 RVA 0x2364980
void DiplomacyAgendaQueenNile::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2364990
bool DiplomacyAgendaQueenNile::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopMilitaryPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopMilitaryPercentage", 25 * 256)) * 0.01f;
    m_TopMilitaryBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopMilitaryBonus", 8 * 256));
    m_EquivalentMilitaryPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("EquivalentMilitaryPercentage", 20 * 256)) * 0.01f;
    m_BetterMilitaryBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("BetterMilitaryBonus", 5 * 256));
    return true;
}

// Linux XP2 RVA 0x2364b20
bool DiplomacyAgendaQueenNile::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const int owner = GetOwner()->GetStats()->GetMilitaryStrength(-1, false);
        const int subject = object->GetStats()->GetMilitaryStrength(-1, false);
        unsigned bonus = 0;
        if (subject > (1.f + m_EquivalentMilitaryPercentage) * owner) bonus = m_BetterMilitaryBonus;
        else if (subject < (1.f - m_EquivalentMilitaryPercentage) * owner) bonus = 0u - m_BetterMilitaryBonus;
        int rank = 1, count = 1;
        for (const int id : manager.GetAliveMajors()) {
            if (id == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            rank += manager.GetPlayer(id)->GetStats()->GetMilitaryStrength(-1, false) > subject;
        }
        if (rank <= m_TopMilitaryPercentage * count) bonus += m_TopMilitaryBonus;
        else if (rank >= (1.f - m_TopMilitaryPercentage) * count) bonus -= m_TopMilitaryBonus;
        value = int(bonus);
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2364d10
bool DiplomacyAgendaQueenNile::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2364d20
bool DiplomacyAgendaQueenNile::SupportsRemove() const { return false; }

// XP2 pending 0x2364d30
void DiplomacyAgendaQueenNile::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2364d30: push   r14
    0x2364d32: push   rbx
    0x2364d33: sub    rsp,0x18
    0x2364d37: mov    rbx,rsi
    0x2364d3a: mov    r14,rdi
    0x2364d3d: mov    rax,QWORD PTR [rcx]
    0x2364d40: mov    QWORD PTR [rsp+0x8],rax
    0x2364d45: mov    rax,QWORD PTR [rcx+0x8]
    0x2364d49: mov    QWORD PTR [rsp+0x10],rax
    0x2364d4e: test   rax,rax
    0x2364d51: je     2364d5c
    0x2364d53: lock add QWORD PTR [rax+0x8],0x1
    0x2364d5c: lea    rcx,[rsp+0x8]
    0x2364d61: mov    rdi,r14
    0x2364d64: mov    rsi,rbx
    0x2364d67: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2364d6c: lea    rdi,[rsp+0x8]
    0x2364d71: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364d76: movss  xmm0,DWORD PTR [r14+0x78]
    0x2364d7c: mov    rdi,rbx
    0x2364d7f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2364d84: movss  xmm0,DWORD PTR [r14+0x7c]
    0x2364d8a: mov    rdi,rax
    0x2364d8d: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2364d92: mov    esi,DWORD PTR [r14+0x80]
    0x2364d99: mov    rdi,rax
    0x2364d9c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364da1: mov    esi,DWORD PTR [r14+0x84]
    0x2364da8: mov    rdi,rax
    0x2364dab: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364db0: mov    rdi,rbx
    0x2364db3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364db8: lea    esi,[rax-0x3]
    0x2364dbb: lea    rdx,[rip+0xb34ff9]        # 2e99dbb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x468b>
    0x2364dc2: mov    rdi,rbx
    0x2364dc5: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364dca: mov    rdi,rbx
    0x2364dcd: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364dd2: lea    esi,[rax-0x2]
    0x2364dd5: lea    rdx,[rip+0xb35419]        # 2e9a1f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ac5>
    0x2364ddc: mov    rdi,rbx
    0x2364ddf: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364de4: mov    rdi,rbx
    0x2364de7: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364dec: lea    esi,[rax-0x1]
    0x2364def: lea    rdx,[rip+0xb353bd]        # 2e9a1b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a83>
    0x2364df6: mov    rdi,rbx
    0x2364df9: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364dfe: mov    rdi,rbx
    0x2364e01: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364e06: lea    rdx,[rip+0xb353d4]        # 2e9a1e1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ab1>
    0x2364e0d: mov    rdi,rbx
    0x2364e10: mov    esi,eax
    0x2364e12: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364e17: add    rsp,0x18
    0x2364e1b: pop    rbx
    0x2364e1c: pop    r14
    0x2364e1e: ret
    0x2364e1f: mov    rbx,rax
    0x2364e22: lea    rdi,[rsp+0x8]
    0x2364e27: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364e2c: mov    rdi,rbx
    0x2364e2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2364d30);
}

// Linux XP2 RVA 0x2433fa0
const char * DiplomacyAgendaQueenNile::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_QUEEN_NILE";
}

} // namespace GameEffects::Effects
