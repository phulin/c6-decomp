#include "xp2/GameCore/Definition/ObsoletePolicyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2204f60
GameCore::Definition::ObsoletePolicy * ObsoletePolicyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204f60: push   r14
    0x2204f62: push   rbx
    0x2204f63: push   rax
    0x2204f64: mov    r14,rdi
    0x2204f67: mov    edi,0x58
    0x2204f6c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204f71: mov    rbx,rax
    0x2204f74: xorps  xmm0,xmm0
    0x2204f77: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2204f7b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2204f7f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2204f83: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2204f87: movaps XMMWORD PTR [rbx],xmm0
    0x2204f8a: mov    QWORD PTR [rbx+0x50],0x0
    0x2204f92: mov    rdi,rbx
    0x2204f95: call   1e027e0 <GameCore::Definition::ObsoletePolicy::ObsoletePolicy()@plt>
    0x2204f9a: mov    rax,QWORD PTR [r14]
    0x2204f9d: xor    esi,esi
    0x2204f9f: mov    rdi,r14
    0x2204fa2: call   QWORD PTR [rax+0xf8]
    0x2204fa8: mov    rdi,rbx
    0x2204fab: mov    esi,eax
    0x2204fad: call   1e226f0 <GameCore::Definition::ObsoletePolicy::SetDatabaseRowId(int)@plt>
    0x2204fb2: mov    rax,QWORD PTR [r14]
    0x2204fb5: mov    esi,0x1
    0x2204fba: mov    rdi,r14
    0x2204fbd: call   QWORD PTR [rax+0xd0]
    0x2204fc3: cmp    eax,0x5
    0x2204fc6: jne    2204fcf
    0x2204fc8: xor    esi,esi
    0x2204fca: mov    rdi,rbx
    0x2204fcd: jmp    2204fe6
    0x2204fcf: mov    rax,QWORD PTR [r14]
    0x2204fd2: mov    esi,0x1
    0x2204fd7: mov    rdi,r14
    0x2204fda: call   QWORD PTR [rax+0xe8]
    0x2204fe0: mov    rdi,rbx
    0x2204fe3: mov    rsi,rax
    0x2204fe6: call   1f9a4e0 <GameCore::Definition::ObsoletePolicy::SetObsoletePolicy(char const*)@plt>
    0x2204feb: mov    rax,QWORD PTR [r14]
    0x2204fee: mov    esi,0x2
    0x2204ff3: mov    rdi,r14
    0x2204ff6: call   QWORD PTR [rax+0xe8]
    0x2204ffc: mov    rdi,rbx
    0x2204fff: mov    rsi,rax
    0x2205002: call   1e3d030 <GameCore::Definition::ObsoletePolicy::SetPolicyType(char const*)@plt>
    0x2205007: mov    rax,QWORD PTR [r14]
    0x220500a: mov    esi,0x3
    0x220500f: mov    rdi,r14
    0x2205012: call   QWORD PTR [rax+0xd0]
    0x2205018: cmp    eax,0x5
    0x220501b: jne    2205024
    0x220501d: xor    esi,esi
    0x220501f: mov    rdi,rbx
    0x2205022: jmp    220503b
    0x2205024: mov    rax,QWORD PTR [r14]
    0x2205027: mov    esi,0x3
    0x220502c: mov    rdi,r14
    0x220502f: call   QWORD PTR [rax+0xe8]
    0x2205035: mov    rdi,rbx
    0x2205038: mov    rsi,rax
    0x220503b: call   1e914b0 <GameCore::Definition::ObsoletePolicy::SetRequiresAvailableGreatPersonClass(char const*)@plt>
    0x2205040: mov    rax,rbx
    0x2205043: add    rsp,0x8
    0x2205047: pop    rbx
    0x2205048: pop    r14
    0x220504a: ret
    0x220504b: mov    r14,rax
    0x220504e: mov    rdi,rbx
    0x2205051: call   1e79f60 <operator delete(void*)@plt>
    0x2205056: mov    rdi,r14
    0x2205059: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2204f60);
}

// XP2 pending 0x2205060
const char * ObsoletePolicyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2205060: lea    rax,[rip+0xc39c74]        # 2e3ecdb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x90bb>
    0x2205067: ret
    */
    xp2::unimplemented(0x2205060);
}

// XP2 pending 0x2205070
const char * ObsoletePolicyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2205070: lea    rax,[rip+0xc39c8a]        # 2e3ed01 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x90e1>
    0x2205077: ret
    */
    xp2::unimplemented(0x2205070);
}

} // namespace xp2::GameCore::Definition
