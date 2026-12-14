#include "xp2/GameCore/Definition/GovernmentTierCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fb0b0
GameCore::Definition::GovernmentTier * GovernmentTierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb0b0: push   r14
    0x21fb0b2: push   rbx
    0x21fb0b3: push   rax
    0x21fb0b4: mov    r14,rdi
    0x21fb0b7: mov    edi,0x40
    0x21fb0bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb0c1: mov    rbx,rax
    0x21fb0c4: xorps  xmm0,xmm0
    0x21fb0c7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fb0cb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fb0cf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb0d3: movaps XMMWORD PTR [rbx],xmm0
    0x21fb0d6: mov    rdi,rbx
    0x21fb0d9: call   1e2f5d0 <GameCore::Definition::GovernmentTier::GovernmentTier()@plt>
    0x21fb0de: mov    rax,QWORD PTR [r14]
    0x21fb0e1: xor    esi,esi
    0x21fb0e3: mov    rdi,r14
    0x21fb0e6: call   QWORD PTR [rax+0xf8]
    0x21fb0ec: mov    rdi,rbx
    0x21fb0ef: mov    esi,eax
    0x21fb0f1: call   1f498c0 <GameCore::Definition::GovernmentTier::SetDatabaseRowId(int)@plt>
    0x21fb0f6: mov    rax,QWORD PTR [r14]
    0x21fb0f9: mov    esi,0x1
    0x21fb0fe: mov    rdi,r14
    0x21fb101: call   QWORD PTR [rax+0xf8]
    0x21fb107: mov    rdi,rbx
    0x21fb10a: mov    esi,eax
    0x21fb10c: call   1e53ac0 <GameCore::Definition::GovernmentTier::SetSorting(int)@plt>
    0x21fb111: mov    rax,QWORD PTR [r14]
    0x21fb114: mov    esi,0x2
    0x21fb119: mov    rdi,r14
    0x21fb11c: call   QWORD PTR [rax+0xe8]
    0x21fb122: mov    rdi,rbx
    0x21fb125: mov    rsi,rax
    0x21fb128: call   1e6bc30 <GameCore::Definition::GovernmentTier::SetTierType(char const*)@plt>
    0x21fb12d: mov    rax,rbx
    0x21fb130: add    rsp,0x8
    0x21fb134: pop    rbx
    0x21fb135: pop    r14
    0x21fb137: ret
    0x21fb138: mov    r14,rax
    0x21fb13b: mov    rdi,rbx
    0x21fb13e: call   1e79f60 <operator delete(void*)@plt>
    0x21fb143: mov    rdi,r14
    0x21fb146: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fb0b0);
}

// XP2 pending 0x21fb150
const char * GovernmentTierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb150: lea    rax,[rip+0xc4076a]        # 2e3b8c1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5ca1>
    0x21fb157: ret
    */
    xp2::unimplemented(0x21fb150);
}

// XP2 pending 0x21fb160
const char * GovernmentTierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb160: lea    rax,[rip+0xc4077f]        # 2e3b8e6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5cc6>
    0x21fb167: ret
    */
    xp2::unimplemented(0x21fb160);
}

} // namespace xp2::GameCore::Definition
