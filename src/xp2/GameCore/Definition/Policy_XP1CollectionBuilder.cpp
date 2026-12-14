#include "xp2/GameCore/Definition/Policy_XP1CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2205af0
GameCore::Definition::Policy_XP1 * Policy_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2205af0: push   r14
    0x2205af2: push   rbx
    0x2205af3: push   rax
    0x2205af4: mov    rbx,rdi
    0x2205af7: mov    edi,0x60
    0x2205afc: call   1e72570 <operator new(unsigned long)@plt>
    0x2205b01: mov    r14,rax
    0x2205b04: xorps  xmm0,xmm0
    0x2205b07: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2205b0c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2205b11: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2205b16: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2205b1b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2205b20: movaps XMMWORD PTR [r14],xmm0
    0x2205b24: mov    rdi,r14
    0x2205b27: call   1e567a0 <GameCore::Definition::Policy_XP1::Policy_XP1()@plt>
    0x2205b2c: mov    rax,QWORD PTR [rbx]
    0x2205b2f: xor    esi,esi
    0x2205b31: mov    rdi,rbx
    0x2205b34: call   QWORD PTR [rax+0xf8]
    0x2205b3a: mov    rdi,r14
    0x2205b3d: mov    esi,eax
    0x2205b3f: call   1e94310 <GameCore::Definition::Policy_XP1::SetDatabaseRowId(int)@plt>
    0x2205b44: mov    rax,QWORD PTR [rbx]
    0x2205b47: mov    esi,0x1
    0x2205b4c: mov    rdi,rbx
    0x2205b4f: call   QWORD PTR [rax+0xd0]
    0x2205b55: cmp    eax,0x5
    0x2205b58: jne    2205b61
    0x2205b5a: xor    esi,esi
    0x2205b5c: mov    rdi,r14
    0x2205b5f: jmp    2205b78
    0x2205b61: mov    rax,QWORD PTR [rbx]
    0x2205b64: mov    esi,0x1
    0x2205b69: mov    rdi,rbx
    0x2205b6c: call   QWORD PTR [rax+0xe8]
    0x2205b72: mov    rdi,r14
    0x2205b75: mov    rsi,rax
    0x2205b78: call   1f97b40 <GameCore::Definition::Policy_XP1::SetMaximumGameEra(char const*)@plt>
    0x2205b7d: mov    rax,QWORD PTR [rbx]
    0x2205b80: mov    esi,0x2
    0x2205b85: mov    rdi,rbx
    0x2205b88: call   QWORD PTR [rax+0xd0]
    0x2205b8e: cmp    eax,0x5
    0x2205b91: jne    2205b9a
    0x2205b93: xor    esi,esi
    0x2205b95: mov    rdi,r14
    0x2205b98: jmp    2205bb1
    0x2205b9a: mov    rax,QWORD PTR [rbx]
    0x2205b9d: mov    esi,0x2
    0x2205ba2: mov    rdi,rbx
    0x2205ba5: call   QWORD PTR [rax+0xe8]
    0x2205bab: mov    rdi,r14
    0x2205bae: mov    rsi,rax
    0x2205bb1: call   1ec7aa0 <GameCore::Definition::Policy_XP1::SetMinimumGameEra(char const*)@plt>
    0x2205bb6: mov    rax,QWORD PTR [rbx]
    0x2205bb9: mov    esi,0x3
    0x2205bbe: mov    rdi,rbx
    0x2205bc1: call   QWORD PTR [rax+0xe8]
    0x2205bc7: mov    rdi,r14
    0x2205bca: mov    rsi,rax
    0x2205bcd: call   1e0e5c0 <GameCore::Definition::Policy_XP1::SetPolicyType(char const*)@plt>
    0x2205bd2: mov    rax,QWORD PTR [rbx]
    0x2205bd5: mov    esi,0x4
    0x2205bda: mov    rdi,rbx
    0x2205bdd: call   QWORD PTR [rax+0xf0]
    0x2205be3: movzx  esi,al
    0x2205be6: mov    rdi,r14
    0x2205be9: call   1e1ce70 <GameCore::Definition::Policy_XP1::SetIsRequiresDarkAge(bool)@plt>
    0x2205bee: mov    rax,QWORD PTR [rbx]
    0x2205bf1: mov    esi,0x5
    0x2205bf6: mov    rdi,rbx
    0x2205bf9: call   QWORD PTR [rax+0xf0]
    0x2205bff: movzx  esi,al
    0x2205c02: mov    rdi,r14
    0x2205c05: call   1f66ee0 <GameCore::Definition::Policy_XP1::SetIsRequiresGoldenAge(bool)@plt>
    0x2205c0a: mov    rax,r14
    0x2205c0d: add    rsp,0x8
    0x2205c11: pop    rbx
    0x2205c12: pop    r14
    0x2205c14: ret
    0x2205c15: mov    rbx,rax
    0x2205c18: mov    rdi,r14
    0x2205c1b: call   1e79f60 <operator delete(void*)@plt>
    0x2205c20: mov    rdi,rbx
    0x2205c23: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205af0);
}

// XP2 pending 0x2205c30
const char * Policy_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2205c30: lea    rax,[rip+0xc393a7]        # 2e3efde <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x93be>
    0x2205c37: ret
    */
    xp2::unimplemented(0x2205c30);
}

// XP2 pending 0x2205c40
const char * Policy_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2205c40: lea    rax,[rip+0xc393b9]        # 2e3f000 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x93e0>
    0x2205c47: ret
    */
    xp2::unimplemented(0x2205c40);
}

} // namespace xp2::GameCore::Definition
