#include "xp2/GameCore/Definition/DiplomaticStateCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f3480
GameCore::Definition::DiplomaticState * DiplomaticStateCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3480: push   r14
    0x21f3482: push   rbx
    0x21f3483: push   rax
    0x21f3484: mov    r14,rdi
    0x21f3487: mov    edi,0x80
    0x21f348c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3491: mov    rbx,rax
    0x21f3494: xorps  xmm0,xmm0
    0x21f3497: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x21f349b: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21f349f: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21f34a3: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21f34a7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f34ab: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f34af: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f34b3: movaps XMMWORD PTR [rbx],xmm0
    0x21f34b6: mov    rdi,rbx
    0x21f34b9: call   1f25430 <GameCore::Definition::DiplomaticState::DiplomaticState()@plt>
    0x21f34be: mov    rax,QWORD PTR [r14]
    0x21f34c1: xor    esi,esi
    0x21f34c3: mov    rdi,r14
    0x21f34c6: call   QWORD PTR [rax+0xf8]
    0x21f34cc: mov    rdi,rbx
    0x21f34cf: mov    esi,eax
    0x21f34d1: call   1fb0900 <GameCore::Definition::DiplomaticState::SetDatabaseRowId(int)@plt>
    0x21f34d6: mov    rax,QWORD PTR [r14]
    0x21f34d9: mov    esi,0x1
    0x21f34de: mov    rdi,r14
    0x21f34e1: call   QWORD PTR [rax+0xf8]
    0x21f34e7: mov    rdi,rbx
    0x21f34ea: mov    esi,eax
    0x21f34ec: call   1e54200 <GameCore::Definition::DiplomaticState::SetDiplomaticYieldBonus(int)@plt>
    0x21f34f1: mov    rax,QWORD PTR [r14]
    0x21f34f4: mov    esi,0x2
    0x21f34f9: mov    rdi,r14
    0x21f34fc: call   QWORD PTR [rax+0xe8]
    0x21f3502: mov    rdi,rbx
    0x21f3505: mov    rsi,rax
    0x21f3508: call   1e2c4d0 <GameCore::Definition::DiplomaticState::SetName(char const*)@plt>
    0x21f350d: mov    rax,QWORD PTR [r14]
    0x21f3510: mov    esi,0x3
    0x21f3515: mov    rdi,r14
    0x21f3518: call   QWORD PTR [rax+0xf8]
    0x21f351e: mov    rdi,rbx
    0x21f3521: mov    esi,eax
    0x21f3523: call   1e27c40 <GameCore::Definition::DiplomaticState::SetRelationshipLevel(int)@plt>
    0x21f3528: mov    rax,QWORD PTR [r14]
    0x21f352b: mov    esi,0x4
    0x21f3530: mov    rdi,r14
    0x21f3533: call   QWORD PTR [rax+0xe8]
    0x21f3539: mov    rdi,rbx
    0x21f353c: mov    rsi,rax
    0x21f353f: call   1e875d0 <GameCore::Definition::DiplomaticState::SetStateType(char const*)@plt>
    0x21f3544: mov    rax,rbx
    0x21f3547: add    rsp,0x8
    0x21f354b: pop    rbx
    0x21f354c: pop    r14
    0x21f354e: ret
    0x21f354f: mov    r14,rax
    0x21f3552: mov    rdi,rbx
    0x21f3555: call   1e79f60 <operator delete(void*)@plt>
    0x21f355a: mov    rdi,r14
    0x21f355d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f3480);
}

// XP2 pending 0x21f3570
const char * DiplomaticStateCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3570: lea    rax,[rip+0xc45cea]        # 2e39261 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3641>
    0x21f3577: ret
    */
    xp2::unimplemented(0x21f3570);
}

// XP2 pending 0x21f3580
const char * DiplomaticStateCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3580: lea    rax,[rip+0xc45d00]        # 2e39287 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3667>
    0x21f3587: ret
    */
    xp2::unimplemented(0x21f3580);
}

} // namespace xp2::GameCore::Definition
