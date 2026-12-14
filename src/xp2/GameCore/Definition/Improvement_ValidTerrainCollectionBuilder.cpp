#include "xp2/GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200d80
GameCore::Definition::Improvement_ValidTerrain * Improvement_ValidTerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200d80: push   r14
    0x2200d82: push   rbx
    0x2200d83: push   rax
    0x2200d84: mov    r14,rdi
    0x2200d87: mov    edi,0x68
    0x2200d8c: call   1e72570 <operator new(unsigned long)@plt>
    0x2200d91: mov    rbx,rax
    0x2200d94: xorps  xmm0,xmm0
    0x2200d97: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x2200d9b: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2200d9f: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2200da3: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2200da7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2200dab: movaps XMMWORD PTR [rbx],xmm0
    0x2200dae: mov    QWORD PTR [rbx+0x60],0x0
    0x2200db6: mov    rdi,rbx
    0x2200db9: call   1f4ea20 <GameCore::Definition::Improvement_ValidTerrain::Improvement_ValidTerrain()@plt>
    0x2200dbe: mov    rax,QWORD PTR [r14]
    0x2200dc1: xor    esi,esi
    0x2200dc3: mov    rdi,r14
    0x2200dc6: call   QWORD PTR [rax+0xf8]
    0x2200dcc: mov    rdi,rbx
    0x2200dcf: mov    esi,eax
    0x2200dd1: call   1e25b70 <GameCore::Definition::Improvement_ValidTerrain::SetDatabaseRowId(int)@plt>
    0x2200dd6: mov    rax,QWORD PTR [r14]
    0x2200dd9: mov    esi,0x1
    0x2200dde: mov    rdi,r14
    0x2200de1: call   QWORD PTR [rax+0xe8]
    0x2200de7: mov    rdi,rbx
    0x2200dea: mov    rsi,rax
    0x2200ded: call   1e1c430 <GameCore::Definition::Improvement_ValidTerrain::SetImprovementType(char const*)@plt>
    0x2200df2: mov    rax,QWORD PTR [r14]
    0x2200df5: mov    esi,0x2
    0x2200dfa: mov    rdi,r14
    0x2200dfd: call   QWORD PTR [rax+0xd0]
    0x2200e03: cmp    eax,0x5
    0x2200e06: jne    2200e0f
    0x2200e08: xor    esi,esi
    0x2200e0a: mov    rdi,rbx
    0x2200e0d: jmp    2200e26
    0x2200e0f: mov    rax,QWORD PTR [r14]
    0x2200e12: mov    esi,0x2
    0x2200e17: mov    rdi,r14
    0x2200e1a: call   QWORD PTR [rax+0xe8]
    0x2200e20: mov    rdi,rbx
    0x2200e23: mov    rsi,rax
    0x2200e26: call   1fb2930 <GameCore::Definition::Improvement_ValidTerrain::SetPrereqCivic(char const*)@plt>
    0x2200e2b: mov    rax,QWORD PTR [r14]
    0x2200e2e: mov    esi,0x3
    0x2200e33: mov    rdi,r14
    0x2200e36: call   QWORD PTR [rax+0xd0]
    0x2200e3c: cmp    eax,0x5
    0x2200e3f: jne    2200e48
    0x2200e41: xor    esi,esi
    0x2200e43: mov    rdi,rbx
    0x2200e46: jmp    2200e5f
    0x2200e48: mov    rax,QWORD PTR [r14]
    0x2200e4b: mov    esi,0x3
    0x2200e50: mov    rdi,r14
    0x2200e53: call   QWORD PTR [rax+0xe8]
    0x2200e59: mov    rdi,rbx
    0x2200e5c: mov    rsi,rax
    0x2200e5f: call   1e3a110 <GameCore::Definition::Improvement_ValidTerrain::SetPrereqTech(char const*)@plt>
    0x2200e64: mov    rax,QWORD PTR [r14]
    0x2200e67: mov    esi,0x4
    0x2200e6c: mov    rdi,r14
    0x2200e6f: call   QWORD PTR [rax+0xe8]
    0x2200e75: mov    rdi,rbx
    0x2200e78: mov    rsi,rax
    0x2200e7b: call   1e791a0 <GameCore::Definition::Improvement_ValidTerrain::SetTerrainType(char const*)@plt>
    0x2200e80: mov    rax,rbx
    0x2200e83: add    rsp,0x8
    0x2200e87: pop    rbx
    0x2200e88: pop    r14
    0x2200e8a: ret
    0x2200e8b: mov    r14,rax
    0x2200e8e: mov    rdi,rbx
    0x2200e91: call   1e79f60 <operator delete(void*)@plt>
    0x2200e96: mov    rdi,r14
    0x2200e99: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2200d80);
}

// XP2 pending 0x2200ea0
const char * Improvement_ValidTerrainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200ea0: lea    rax,[rip+0xc3c824]        # 2e3d6cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7aab>
    0x2200ea7: ret
    */
    xp2::unimplemented(0x2200ea0);
}

// XP2 pending 0x2200eb0
const char * Improvement_ValidTerrainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200eb0: lea    rax,[rip+0xc3c843]        # 2e3d6fa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7ada>
    0x2200eb7: ret
    */
    xp2::unimplemented(0x2200eb0);
}

} // namespace xp2::GameCore::Definition
