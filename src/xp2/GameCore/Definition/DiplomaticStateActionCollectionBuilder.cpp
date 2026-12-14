#include "xp2/GameCore/Definition/DiplomaticStateActionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f3620
GameCore::Definition::DiplomaticStateAction * DiplomaticStateActionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3620: push   r14
    0x21f3622: push   rbx
    0x21f3623: push   rax
    0x21f3624: mov    rbx,rdi
    0x21f3627: mov    edi,0x50
    0x21f362c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3631: mov    r14,rax
    0x21f3634: xorps  xmm0,xmm0
    0x21f3637: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f363c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f3641: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f3646: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f364b: movaps XMMWORD PTR [r14],xmm0
    0x21f364f: mov    rdi,r14
    0x21f3652: call   1fb1a60 <GameCore::Definition::DiplomaticStateAction::DiplomaticStateAction()@plt>
    0x21f3657: mov    rax,QWORD PTR [rbx]
    0x21f365a: xor    esi,esi
    0x21f365c: mov    rdi,rbx
    0x21f365f: call   QWORD PTR [rax+0xf8]
    0x21f3665: mov    rdi,r14
    0x21f3668: mov    esi,eax
    0x21f366a: call   1f8e5b0 <GameCore::Definition::DiplomaticStateAction::SetDatabaseRowId(int)@plt>
    0x21f366f: mov    rax,QWORD PTR [rbx]
    0x21f3672: mov    esi,0x1
    0x21f3677: mov    rdi,rbx
    0x21f367a: call   QWORD PTR [rax+0xf0]
    0x21f3680: movzx  esi,al
    0x21f3683: mov    rdi,r14
    0x21f3686: call   1f928d0 <GameCore::Definition::DiplomaticStateAction::SetIsAiAllowed(bool)@plt>
    0x21f368b: mov    rax,QWORD PTR [rbx]
    0x21f368e: mov    esi,0x2
    0x21f3693: mov    rdi,rbx
    0x21f3696: call   QWORD PTR [rax+0xf8]
    0x21f369c: mov    rdi,r14
    0x21f369f: mov    esi,eax
    0x21f36a1: call   1f2dff0 <GameCore::Definition::DiplomaticStateAction::SetCost(int)@plt>
    0x21f36a6: mov    rax,QWORD PTR [rbx]
    0x21f36a9: mov    esi,0x3
    0x21f36ae: mov    rdi,rbx
    0x21f36b1: call   QWORD PTR [rax+0xf8]
    0x21f36b7: mov    rdi,r14
    0x21f36ba: mov    esi,eax
    0x21f36bc: call   1f55c50 <GameCore::Definition::DiplomaticStateAction::SetDiplomaticActionType(int)@plt>
    0x21f36c1: mov    rax,QWORD PTR [rbx]
    0x21f36c4: mov    esi,0x4
    0x21f36c9: mov    rdi,rbx
    0x21f36cc: call   QWORD PTR [rax+0xf8]
    0x21f36d2: mov    rdi,r14
    0x21f36d5: mov    esi,eax
    0x21f36d7: call   1f71a90 <GameCore::Definition::DiplomaticStateAction::SetStateType(int)@plt>
    0x21f36dc: mov    rax,QWORD PTR [rbx]
    0x21f36df: mov    esi,0x5
    0x21f36e4: mov    rdi,rbx
    0x21f36e7: call   QWORD PTR [rax+0xf0]
    0x21f36ed: movzx  esi,al
    0x21f36f0: mov    rdi,r14
    0x21f36f3: call   1fb30d0 <GameCore::Definition::DiplomaticStateAction::SetIsTeamOnly(bool)@plt>
    0x21f36f8: mov    rax,QWORD PTR [rbx]
    0x21f36fb: mov    esi,0x6
    0x21f3700: mov    rdi,rbx
    0x21f3703: call   QWORD PTR [rax+0xd0]
    0x21f3709: cmp    eax,0x5
    0x21f370c: jne    21f3715
    0x21f370e: xor    esi,esi
    0x21f3710: mov    rdi,r14
    0x21f3713: jmp    21f372c
    0x21f3715: mov    rax,QWORD PTR [rbx]
    0x21f3718: mov    esi,0x6
    0x21f371d: mov    rdi,rbx
    0x21f3720: call   QWORD PTR [rax+0xe8]
    0x21f3726: mov    rdi,r14
    0x21f3729: mov    rsi,rax
    0x21f372c: call   1ec0920 <GameCore::Definition::DiplomaticStateAction::SetTransitionToState(char const*)@plt>
    0x21f3731: mov    rax,QWORD PTR [rbx]
    0x21f3734: mov    esi,0x7
    0x21f3739: mov    rdi,rbx
    0x21f373c: call   QWORD PTR [rax+0xf8]
    0x21f3742: mov    rdi,r14
    0x21f3745: mov    esi,eax
    0x21f3747: call   1e9b2a0 <GameCore::Definition::DiplomaticStateAction::SetWorth(int)@plt>
    0x21f374c: mov    rax,r14
    0x21f374f: add    rsp,0x8
    0x21f3753: pop    rbx
    0x21f3754: pop    r14
    0x21f3756: ret
    0x21f3757: mov    rbx,rax
    0x21f375a: mov    rdi,r14
    0x21f375d: call   1e79f60 <operator delete(void*)@plt>
    0x21f3762: mov    rdi,rbx
    0x21f3765: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f3620);
}

// XP2 pending 0x21f3770
const char * DiplomaticStateActionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3770: lea    rax,[rip+0xc45b7c]        # 2e392f3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x36d3>
    0x21f3777: ret
    */
    xp2::unimplemented(0x21f3770);
}

// XP2 pending 0x21f3780
const char * DiplomaticStateActionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3780: lea    rax,[rip+0xc45b98]        # 2e3931f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x36ff>
    0x21f3787: ret
    */
    xp2::unimplemented(0x21f3780);
}

} // namespace xp2::GameCore::Definition
