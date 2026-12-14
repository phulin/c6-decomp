#include "xp2/GameCore/Definition/EmergencyBuffCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f6690
GameCore::Definition::EmergencyBuff * EmergencyBuffCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f6690: push   r14
    0x21f6692: push   rbx
    0x21f6693: push   rax
    0x21f6694: mov    r14,rdi
    0x21f6697: mov    edi,0x48
    0x21f669c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f66a1: mov    rbx,rax
    0x21f66a4: xorps  xmm0,xmm0
    0x21f66a7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f66ab: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f66af: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f66b3: movaps XMMWORD PTR [rbx],xmm0
    0x21f66b6: mov    QWORD PTR [rbx+0x40],0x0
    0x21f66be: mov    rdi,rbx
    0x21f66c1: call   1f47be0 <GameCore::Definition::EmergencyBuff::EmergencyBuff()@plt>
    0x21f66c6: mov    rax,QWORD PTR [r14]
    0x21f66c9: xor    esi,esi
    0x21f66cb: mov    rdi,r14
    0x21f66ce: call   QWORD PTR [rax+0xf8]
    0x21f66d4: mov    rdi,rbx
    0x21f66d7: mov    esi,eax
    0x21f66d9: call   1f75600 <GameCore::Definition::EmergencyBuff::SetDatabaseRowId(int)@plt>
    0x21f66de: mov    rax,QWORD PTR [r14]
    0x21f66e1: mov    esi,0x1
    0x21f66e6: mov    rdi,r14
    0x21f66e9: call   QWORD PTR [rax+0xd0]
    0x21f66ef: cmp    eax,0x5
    0x21f66f2: jne    21f66fb
    0x21f66f4: xor    esi,esi
    0x21f66f6: mov    rdi,rbx
    0x21f66f9: jmp    21f6712
    0x21f66fb: mov    rax,QWORD PTR [r14]
    0x21f66fe: mov    esi,0x1
    0x21f6703: mov    rdi,r14
    0x21f6706: call   QWORD PTR [rax+0xe8]
    0x21f670c: mov    rdi,rbx
    0x21f670f: mov    rsi,rax
    0x21f6712: call   1e73b50 <GameCore::Definition::EmergencyBuff::SetDescription(char const*)@plt>
    0x21f6717: mov    rax,QWORD PTR [r14]
    0x21f671a: mov    esi,0x2
    0x21f671f: mov    rdi,r14
    0x21f6722: call   QWORD PTR [rax+0xe8]
    0x21f6728: mov    rdi,rbx
    0x21f672b: mov    rsi,rax
    0x21f672e: call   1f90ec0 <GameCore::Definition::EmergencyBuff::SetEmergencyType(char const*)@plt>
    0x21f6733: mov    rax,QWORD PTR [r14]
    0x21f6736: mov    esi,0x3
    0x21f673b: mov    rdi,r14
    0x21f673e: call   QWORD PTR [rax+0xe8]
    0x21f6744: mov    rdi,rbx
    0x21f6747: mov    rsi,rax
    0x21f674a: call   1f97e20 <GameCore::Definition::EmergencyBuff::SetModifierID(char const*)@plt>
    0x21f674f: mov    rax,rbx
    0x21f6752: add    rsp,0x8
    0x21f6756: pop    rbx
    0x21f6757: pop    r14
    0x21f6759: ret
    0x21f675a: mov    r14,rax
    0x21f675d: mov    rdi,rbx
    0x21f6760: call   1e79f60 <operator delete(void*)@plt>
    0x21f6765: mov    rdi,r14
    0x21f6768: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f6690);
}

// XP2 pending 0x21f6770
const char * EmergencyBuffCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f6770: lea    rax,[rip+0xc43ab7]        # 2e3a22e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x460e>
    0x21f6777: ret
    */
    xp2::unimplemented(0x21f6770);
}

// XP2 pending 0x21f6780
const char * EmergencyBuffCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f6780: lea    rax,[rip+0xc43acb]        # 2e3a252 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4632>
    0x21f6787: ret
    */
    xp2::unimplemented(0x21f6780);
}

} // namespace xp2::GameCore::Definition
