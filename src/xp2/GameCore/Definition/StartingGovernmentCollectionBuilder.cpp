#include "xp2/GameCore/Definition/StartingGovernmentCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218ae0
GameCore::Definition::StartingGovernment * StartingGovernmentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218ae0: push   r14
    0x2218ae2: push   rbx
    0x2218ae3: push   rax
    0x2218ae4: mov    r14,rdi
    0x2218ae7: mov    edi,0x40
    0x2218aec: call   1e72570 <operator new(unsigned long)@plt>
    0x2218af1: mov    rbx,rax
    0x2218af4: xorps  xmm0,xmm0
    0x2218af7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2218afb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2218aff: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2218b03: movaps XMMWORD PTR [rbx],xmm0
    0x2218b06: mov    rdi,rbx
    0x2218b09: call   1f94550 <GameCore::Definition::StartingGovernment::StartingGovernment()@plt>
    0x2218b0e: mov    rax,QWORD PTR [r14]
    0x2218b11: xor    esi,esi
    0x2218b13: mov    rdi,r14
    0x2218b16: call   QWORD PTR [rax+0xf8]
    0x2218b1c: mov    rdi,rbx
    0x2218b1f: mov    esi,eax
    0x2218b21: call   1e0bf80 <GameCore::Definition::StartingGovernment::SetDatabaseRowId(int)@plt>
    0x2218b26: mov    rax,QWORD PTR [r14]
    0x2218b29: mov    esi,0x1
    0x2218b2e: mov    rdi,r14
    0x2218b31: call   QWORD PTR [rax+0xf0]
    0x2218b37: movzx  esi,al
    0x2218b3a: mov    rdi,rbx
    0x2218b3d: call   1e44df0 <GameCore::Definition::StartingGovernment::SetIsChange(bool)@plt>
    0x2218b42: mov    rax,QWORD PTR [r14]
    0x2218b45: mov    esi,0x2
    0x2218b4a: mov    rdi,r14
    0x2218b4d: call   QWORD PTR [rax+0xe8]
    0x2218b53: mov    rdi,rbx
    0x2218b56: mov    rsi,rax
    0x2218b59: call   1f43e10 <GameCore::Definition::StartingGovernment::SetEra(char const*)@plt>
    0x2218b5e: mov    rax,QWORD PTR [r14]
    0x2218b61: mov    esi,0x3
    0x2218b66: mov    rdi,r14
    0x2218b69: call   QWORD PTR [rax+0xe8]
    0x2218b6f: mov    rdi,rbx
    0x2218b72: mov    rsi,rax
    0x2218b75: call   1f0de60 <GameCore::Definition::StartingGovernment::SetGovernment(char const*)@plt>
    0x2218b7a: mov    rax,rbx
    0x2218b7d: add    rsp,0x8
    0x2218b81: pop    rbx
    0x2218b82: pop    r14
    0x2218b84: ret
    0x2218b85: mov    r14,rax
    0x2218b88: mov    rdi,rbx
    0x2218b8b: call   1e79f60 <operator delete(void*)@plt>
    0x2218b90: mov    rdi,r14
    0x2218b93: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2218ae0);
}

// XP2 pending 0x2218ba0
const char * StartingGovernmentCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218ba0: lea    rax,[rip+0xc29114]        # 2e41cbb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc09b>
    0x2218ba7: ret
    */
    xp2::unimplemented(0x2218ba0);
}

// XP2 pending 0x2218bb0
const char * StartingGovernmentCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218bb0: lea    rax,[rip+0xc2912d]        # 2e41ce4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc0c4>
    0x2218bb7: ret
    */
    xp2::unimplemented(0x2218bb0);
}

} // namespace xp2::GameCore::Definition
