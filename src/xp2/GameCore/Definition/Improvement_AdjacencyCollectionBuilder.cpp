#include "xp2/GameCore/Definition/Improvement_AdjacencyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ffca0
GameCore::Definition::Improvement_Adjacency * Improvement_AdjacencyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ffca0: push   r14
    0x21ffca2: push   rbx
    0x21ffca3: push   rax
    0x21ffca4: mov    r14,rdi
    0x21ffca7: mov    edi,0x30
    0x21ffcac: call   1e72570 <operator new(unsigned long)@plt>
    0x21ffcb1: mov    rbx,rax
    0x21ffcb4: xorps  xmm0,xmm0
    0x21ffcb7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ffcbb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ffcbf: movaps XMMWORD PTR [rbx],xmm0
    0x21ffcc2: mov    rdi,rbx
    0x21ffcc5: call   1e66f60 <GameCore::Definition::Improvement_Adjacency::Improvement_Adjacency()@plt>
    0x21ffcca: mov    rax,QWORD PTR [r14]
    0x21ffccd: xor    esi,esi
    0x21ffccf: mov    rdi,r14
    0x21ffcd2: call   QWORD PTR [rax+0xf8]
    0x21ffcd8: mov    rdi,rbx
    0x21ffcdb: mov    esi,eax
    0x21ffcdd: call   1f272b0 <GameCore::Definition::Improvement_Adjacency::SetDatabaseRowId(int)@plt>
    0x21ffce2: mov    rax,QWORD PTR [r14]
    0x21ffce5: mov    esi,0x1
    0x21ffcea: mov    rdi,r14
    0x21ffced: call   QWORD PTR [rax+0xe8]
    0x21ffcf3: mov    rdi,rbx
    0x21ffcf6: mov    rsi,rax
    0x21ffcf9: call   1ea8b50 <GameCore::Definition::Improvement_Adjacency::SetImprovementType(char const*)@plt>
    0x21ffcfe: mov    rax,QWORD PTR [r14]
    0x21ffd01: mov    esi,0x2
    0x21ffd06: mov    rdi,r14
    0x21ffd09: call   QWORD PTR [rax+0xe8]
    0x21ffd0f: mov    rdi,rbx
    0x21ffd12: mov    rsi,rax
    0x21ffd15: call   1e991e0 <GameCore::Definition::Improvement_Adjacency::SetYieldChangeId(char const*)@plt>
    0x21ffd1a: mov    rax,rbx
    0x21ffd1d: add    rsp,0x8
    0x21ffd21: pop    rbx
    0x21ffd22: pop    r14
    0x21ffd24: ret
    0x21ffd25: mov    r14,rax
    0x21ffd28: mov    rdi,rbx
    0x21ffd2b: call   1e79f60 <operator delete(void*)@plt>
    0x21ffd30: mov    rdi,r14
    0x21ffd33: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ffca0);
}

// XP2 pending 0x21ffd40
const char * Improvement_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ffd40: lea    rax,[rip+0xc3d361]        # 2e3d0a8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7488>
    0x21ffd47: ret
    */
    xp2::unimplemented(0x21ffd40);
}

// XP2 pending 0x21ffd50
const char * Improvement_AdjacencyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ffd50: lea    rax,[rip+0xc3d37e]        # 2e3d0d5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x74b5>
    0x21ffd57: ret
    */
    xp2::unimplemented(0x21ffd50);
}

} // namespace xp2::GameCore::Definition
