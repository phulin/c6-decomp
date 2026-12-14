#include "xp2/GameCore/Definition/Resource_ConditionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22159c0
GameCore::Definition::Resource_Condition * Resource_ConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22159c0: push   r14
    0x22159c2: push   rbx
    0x22159c3: push   rax
    0x22159c4: mov    r14,rdi
    0x22159c7: mov    edi,0x38
    0x22159cc: call   1e72570 <operator new(unsigned long)@plt>
    0x22159d1: mov    rbx,rax
    0x22159d4: xorps  xmm0,xmm0
    0x22159d7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22159db: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22159df: movaps XMMWORD PTR [rbx],xmm0
    0x22159e2: mov    QWORD PTR [rbx+0x30],0x0
    0x22159ea: mov    rdi,rbx
    0x22159ed: call   1f96b90 <GameCore::Definition::Resource_Condition::Resource_Condition()@plt>
    0x22159f2: mov    rax,QWORD PTR [r14]
    0x22159f5: xor    esi,esi
    0x22159f7: mov    rdi,r14
    0x22159fa: call   QWORD PTR [rax+0xf8]
    0x2215a00: mov    rdi,rbx
    0x2215a03: mov    esi,eax
    0x2215a05: call   1e8d7a0 <GameCore::Definition::Resource_Condition::SetDatabaseRowId(int)@plt>
    0x2215a0a: mov    rax,QWORD PTR [r14]
    0x2215a0d: mov    esi,0x1
    0x2215a12: mov    rdi,r14
    0x2215a15: call   QWORD PTR [rax+0xe8]
    0x2215a1b: mov    rdi,rbx
    0x2215a1e: mov    rsi,rax
    0x2215a21: call   1e808b0 <GameCore::Definition::Resource_Condition::SetResourceType(char const*)@plt>
    0x2215a26: mov    rax,QWORD PTR [r14]
    0x2215a29: mov    esi,0x2
    0x2215a2e: mov    rdi,r14
    0x2215a31: call   QWORD PTR [rax+0xf0]
    0x2215a37: movzx  esi,al
    0x2215a3a: mov    rdi,rbx
    0x2215a3d: call   1f9f650 <GameCore::Definition::Resource_Condition::SetIsUnlocksFromEffect(bool)@plt>
    0x2215a42: mov    rax,rbx
    0x2215a45: add    rsp,0x8
    0x2215a49: pop    rbx
    0x2215a4a: pop    r14
    0x2215a4c: ret
    0x2215a4d: mov    r14,rax
    0x2215a50: mov    rdi,rbx
    0x2215a53: call   1e79f60 <operator delete(void*)@plt>
    0x2215a58: mov    rdi,r14
    0x2215a5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22159c0);
}

// XP2 pending 0x2215a60
const char * Resource_ConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215a60: lea    rax,[rip+0xc2afab]        # 2e40a12 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xadf2>
    0x2215a67: ret
    */
    xp2::unimplemented(0x2215a60);
}

// XP2 pending 0x2215a70
const char * Resource_ConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215a70: lea    rax,[rip+0xc2afc4]        # 2e40a3b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xae1b>
    0x2215a77: ret
    */
    xp2::unimplemented(0x2215a70);
}

} // namespace xp2::GameCore::Definition
