#include "xp2/GameCore/Definition/Improvement_ValidResourceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200b80
GameCore::Definition::Improvement_ValidResource * Improvement_ValidResourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200b80: push   r14
    0x2200b82: push   rbx
    0x2200b83: push   rax
    0x2200b84: mov    r14,rdi
    0x2200b87: mov    edi,0x40
    0x2200b8c: call   1e72570 <operator new(unsigned long)@plt>
    0x2200b91: mov    rbx,rax
    0x2200b94: xorps  xmm0,xmm0
    0x2200b97: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2200b9b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2200b9f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2200ba3: movaps XMMWORD PTR [rbx],xmm0
    0x2200ba6: mov    rdi,rbx
    0x2200ba9: call   1e9b820 <GameCore::Definition::Improvement_ValidResource::Improvement_ValidResource()@plt>
    0x2200bae: mov    rax,QWORD PTR [r14]
    0x2200bb1: xor    esi,esi
    0x2200bb3: mov    rdi,r14
    0x2200bb6: call   QWORD PTR [rax+0xf8]
    0x2200bbc: mov    rdi,rbx
    0x2200bbf: mov    esi,eax
    0x2200bc1: call   1ea9ae0 <GameCore::Definition::Improvement_ValidResource::SetDatabaseRowId(int)@plt>
    0x2200bc6: mov    rax,QWORD PTR [r14]
    0x2200bc9: mov    esi,0x1
    0x2200bce: mov    rdi,r14
    0x2200bd1: call   QWORD PTR [rax+0xe8]
    0x2200bd7: mov    rdi,rbx
    0x2200bda: mov    rsi,rax
    0x2200bdd: call   1e2b850 <GameCore::Definition::Improvement_ValidResource::SetImprovementType(char const*)@plt>
    0x2200be2: mov    rax,QWORD PTR [r14]
    0x2200be5: mov    esi,0x2
    0x2200bea: mov    rdi,r14
    0x2200bed: call   QWORD PTR [rax+0xf0]
    0x2200bf3: movzx  esi,al
    0x2200bf6: mov    rdi,rbx
    0x2200bf9: call   1f90ab0 <GameCore::Definition::Improvement_ValidResource::SetIsMustRemoveFeature(bool)@plt>
    0x2200bfe: mov    rax,QWORD PTR [r14]
    0x2200c01: mov    esi,0x3
    0x2200c06: mov    rdi,r14
    0x2200c09: call   QWORD PTR [rax+0xe8]
    0x2200c0f: mov    rdi,rbx
    0x2200c12: mov    rsi,rax
    0x2200c15: call   1f07240 <GameCore::Definition::Improvement_ValidResource::SetResourceType(char const*)@plt>
    0x2200c1a: mov    rax,rbx
    0x2200c1d: add    rsp,0x8
    0x2200c21: pop    rbx
    0x2200c22: pop    r14
    0x2200c24: ret
    0x2200c25: mov    r14,rax
    0x2200c28: mov    rdi,rbx
    0x2200c2b: call   1e79f60 <operator delete(void*)@plt>
    0x2200c30: mov    rdi,r14
    0x2200c33: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2200b80);
}

// XP2 pending 0x2200c40
const char * Improvement_ValidResourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200c40: lea    rax,[rip+0xc3c9e6]        # 2e3d62d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7a0d>
    0x2200c47: ret
    */
    xp2::unimplemented(0x2200c40);
}

// XP2 pending 0x2200c50
const char * Improvement_ValidResourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200c50: lea    rax,[rip+0xc3ca06]        # 2e3d65d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7a3d>
    0x2200c57: ret
    */
    xp2::unimplemented(0x2200c50);
}

} // namespace xp2::GameCore::Definition
