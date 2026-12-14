#include "xp2/GameEffects/Effects/DiplomacyBrokenPledge.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ac770
const char * DiplomacyBrokenPledge::GetTypeName() {
    /* XP2 assembly
    0x23ac770: lea    rax,[rip+0xaf2bbf]        # 2e9f336 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c06>
    0x23ac777: ret
    */
    xp2::unimplemented(0x23ac770);
}

// XP2 pending 0x23ac780
void DiplomacyBrokenPledge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ac780: ret
    */
    xp2::unimplemented(0x23ac780);
}

// XP2 pending 0x23ac900
void DiplomacyBrokenPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23ac900: push   rbx
    0x23ac901: sub    rsp,0x10
    0x23ac905: mov    rax,QWORD PTR [rcx]
    0x23ac908: mov    QWORD PTR [rsp],rax
    0x23ac90c: mov    rax,QWORD PTR [rcx+0x8]
    0x23ac910: mov    QWORD PTR [rsp+0x8],rax
    0x23ac915: test   rax,rax
    0x23ac918: je     23ac923
    0x23ac91a: lock add QWORD PTR [rax+0x8],0x1
    0x23ac923: mov    rcx,rsp
    0x23ac926: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23ac92b: mov    rdi,rsp
    0x23ac92e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ac933: add    rsp,0x10
    0x23ac937: pop    rbx
    0x23ac938: ret
    0x23ac939: mov    rbx,rax
    0x23ac93c: mov    rdi,rsp
    0x23ac93f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ac944: mov    rdi,rbx
    0x23ac947: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23ac900);
}

// XP2 pending 0x2436af0
DiplomacyBrokenPledge::~DiplomacyBrokenPledge() {
    /* XP2 assembly
    0x2436af0: push   rbx
    0x2436af1: mov    rbx,rdi
    0x2436af4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436af9: mov    rdi,rbx
    0x2436afc: pop    rbx
    0x2436afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436af0);
}

// XP2 pending 0x2436b10
const char * DiplomacyBrokenPledge::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436b10: lea    rax,[rip+0xa6f0ca]        # 2ea5be1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x104b1>
    0x2436b17: ret
    */
    xp2::unimplemented(0x2436b10);
}

} // namespace xp2::GameEffects::Effects
