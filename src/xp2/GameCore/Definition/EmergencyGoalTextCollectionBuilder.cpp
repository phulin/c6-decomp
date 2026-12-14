#include "xp2/GameCore/Definition/EmergencyGoalTextCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f6a20
GameCore::Definition::EmergencyGoalText * EmergencyGoalTextCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f6a20: push   r14
    0x21f6a22: push   rbx
    0x21f6a23: push   rax
    0x21f6a24: mov    rbx,rdi
    0x21f6a27: mov    edi,0x88
    0x21f6a2c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f6a31: mov    r14,rax
    0x21f6a34: xorps  xmm0,xmm0
    0x21f6a37: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f6a3c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f6a41: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f6a46: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f6a4b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f6a50: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f6a55: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f6a5a: movaps XMMWORD PTR [r14],xmm0
    0x21f6a5e: mov    QWORD PTR [r14+0x80],0x0
    0x21f6a69: mov    rdi,r14
    0x21f6a6c: call   1f2e5f0 <GameCore::Definition::EmergencyGoalText::EmergencyGoalText()@plt>
    0x21f6a71: mov    rax,QWORD PTR [rbx]
    0x21f6a74: xor    esi,esi
    0x21f6a76: mov    rdi,rbx
    0x21f6a79: call   QWORD PTR [rax+0xf8]
    0x21f6a7f: mov    rdi,r14
    0x21f6a82: mov    esi,eax
    0x21f6a84: call   1ec1470 <GameCore::Definition::EmergencyGoalText::SetDatabaseRowId(int)@plt>
    0x21f6a89: mov    rax,QWORD PTR [rbx]
    0x21f6a8c: mov    esi,0x1
    0x21f6a91: mov    rdi,rbx
    0x21f6a94: call   QWORD PTR [rax+0xd0]
    0x21f6a9a: cmp    eax,0x5
    0x21f6a9d: jne    21f6aa6
    0x21f6a9f: xor    esi,esi
    0x21f6aa1: mov    rdi,r14
    0x21f6aa4: jmp    21f6abd
    0x21f6aa6: mov    rax,QWORD PTR [rbx]
    0x21f6aa9: mov    esi,0x1
    0x21f6aae: mov    rdi,rbx
    0x21f6ab1: call   QWORD PTR [rax+0xe8]
    0x21f6ab7: mov    rdi,r14
    0x21f6aba: mov    rsi,rax
    0x21f6abd: call   1f2dec0 <GameCore::Definition::EmergencyGoalText::SetGoalDescription(char const*)@plt>
    0x21f6ac2: mov    rax,QWORD PTR [rbx]
    0x21f6ac5: mov    esi,0x2
    0x21f6aca: mov    rdi,rbx
    0x21f6acd: call   QWORD PTR [rax+0xe8]
    0x21f6ad3: mov    rdi,r14
    0x21f6ad6: mov    rsi,rax
    0x21f6ad9: call   1ebdfb0 <GameCore::Definition::EmergencyGoalText::SetGoalType(char const*)@plt>
    0x21f6ade: mov    rax,QWORD PTR [rbx]
    0x21f6ae1: mov    esi,0x3
    0x21f6ae6: mov    rdi,rbx
    0x21f6ae9: call   QWORD PTR [rax+0xd0]
    0x21f6aef: cmp    eax,0x5
    0x21f6af2: jne    21f6afb
    0x21f6af4: xor    esi,esi
    0x21f6af6: mov    rdi,r14
    0x21f6af9: jmp    21f6b12
    0x21f6afb: mov    rax,QWORD PTR [rbx]
    0x21f6afe: mov    esi,0x3
    0x21f6b03: mov    rdi,rbx
    0x21f6b06: call   QWORD PTR [rax+0xe8]
    0x21f6b0c: mov    rdi,r14
    0x21f6b0f: mov    rsi,rax
    0x21f6b12: call   1ecb670 <GameCore::Definition::EmergencyGoalText::SetListGoal(char const*)@plt>
    0x21f6b17: mov    rax,QWORD PTR [rbx]
    0x21f6b1a: mov    esi,0x4
    0x21f6b1f: mov    rdi,rbx
    0x21f6b22: call   QWORD PTR [rax+0xd0]
    0x21f6b28: cmp    eax,0x5
    0x21f6b2b: jne    21f6b34
    0x21f6b2d: xor    esi,esi
    0x21f6b2f: mov    rdi,r14
    0x21f6b32: jmp    21f6b4b
    0x21f6b34: mov    rax,QWORD PTR [rbx]
    0x21f6b37: mov    esi,0x4
    0x21f6b3c: mov    rdi,rbx
    0x21f6b3f: call   QWORD PTR [rax+0xe8]
    0x21f6b45: mov    rdi,r14
    0x21f6b48: mov    rsi,rax
    0x21f6b4b: call   1e0bda0 <GameCore::Definition::EmergencyGoalText::SetShortGoalDescription(char const*)@plt>
    0x21f6b50: mov    rax,QWORD PTR [rbx]
    0x21f6b53: mov    esi,0x5
    0x21f6b58: mov    rdi,rbx
    0x21f6b5b: call   QWORD PTR [rax+0xd0]
    0x21f6b61: cmp    eax,0x5
    0x21f6b64: jne    21f6b6d
    0x21f6b66: xor    esi,esi
    0x21f6b68: mov    rdi,r14
    0x21f6b6b: jmp    21f6b84
    0x21f6b6d: mov    rax,QWORD PTR [rbx]
    0x21f6b70: mov    esi,0x5
    0x21f6b75: mov    rdi,rbx
    0x21f6b78: call   QWORD PTR [rax+0xe8]
    0x21f6b7e: mov    rdi,r14
    0x21f6b81: mov    rsi,rax
    0x21f6b84: call   1e040a0 <GameCore::Definition::EmergencyGoalText::SetShortTargetGoalDescription(char const*)@plt>
    0x21f6b89: mov    rax,QWORD PTR [rbx]
    0x21f6b8c: mov    esi,0x6
    0x21f6b91: mov    rdi,rbx
    0x21f6b94: call   QWORD PTR [rax+0xd0]
    0x21f6b9a: cmp    eax,0x5
    0x21f6b9d: jne    21f6ba6
    0x21f6b9f: xor    esi,esi
    0x21f6ba1: mov    rdi,r14
    0x21f6ba4: jmp    21f6bbd
    0x21f6ba6: mov    rax,QWORD PTR [rbx]
    0x21f6ba9: mov    esi,0x6
    0x21f6bae: mov    rdi,rbx
    0x21f6bb1: call   QWORD PTR [rax+0xe8]
    0x21f6bb7: mov    rdi,r14
    0x21f6bba: mov    rsi,rax
    0x21f6bbd: call   1e05c20 <GameCore::Definition::EmergencyGoalText::SetTargetListGoal(char const*)@plt>
    0x21f6bc2: mov    rax,QWORD PTR [rbx]
    0x21f6bc5: mov    esi,0x7
    0x21f6bca: mov    rdi,rbx
    0x21f6bcd: call   QWORD PTR [rax+0xd0]
    0x21f6bd3: cmp    eax,0x5
    0x21f6bd6: jne    21f6bdf
    0x21f6bd8: xor    esi,esi
    0x21f6bda: mov    rdi,r14
    0x21f6bdd: jmp    21f6bf6
    0x21f6bdf: mov    rax,QWORD PTR [rbx]
    0x21f6be2: mov    esi,0x7
    0x21f6be7: mov    rdi,rbx
    0x21f6bea: call   QWORD PTR [rax+0xe8]
    0x21f6bf0: mov    rdi,r14
    0x21f6bf3: mov    rsi,rax
    0x21f6bf6: call   1ee7210 <GameCore::Definition::EmergencyGoalText::SetTentativeGoalDescription(char const*)@plt>
    0x21f6bfb: mov    rax,r14
    0x21f6bfe: add    rsp,0x8
    0x21f6c02: pop    rbx
    0x21f6c03: pop    r14
    0x21f6c05: ret
    0x21f6c06: mov    rbx,rax
    0x21f6c09: mov    rdi,r14
    0x21f6c0c: call   1e79f60 <operator delete(void*)@plt>
    0x21f6c11: mov    rdi,rbx
    0x21f6c14: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f6a20);
}

// XP2 pending 0x21f6c20
const char * EmergencyGoalTextCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f6c20: lea    rax,[rip+0xc43683]        # 2e3a2aa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x468a>
    0x21f6c27: ret
    */
    xp2::unimplemented(0x21f6c20);
}

// XP2 pending 0x21f6c30
const char * EmergencyGoalTextCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f6c30: lea    rax,[rip+0xc4369b]        # 2e3a2d2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x46b2>
    0x21f6c37: ret
    */
    xp2::unimplemented(0x21f6c30);
}

} // namespace xp2::GameCore::Definition
