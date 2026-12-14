#include "xp2/GameCore/Definition/Improvement_YieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2201090
GameCore::Definition::Improvement_YieldChange * Improvement_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201090: push   r14
    0x2201092: push   rbx
    0x2201093: push   rax
    0x2201094: mov    r14,rdi
    0x2201097: mov    edi,0x40
    0x220109c: call   1e72570 <operator new(unsigned long)@plt>
    0x22010a1: mov    rbx,rax
    0x22010a4: xorps  xmm0,xmm0
    0x22010a7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22010ab: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22010af: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22010b3: movaps XMMWORD PTR [rbx],xmm0
    0x22010b6: mov    rdi,rbx
    0x22010b9: call   1ee3140 <GameCore::Definition::Improvement_YieldChange::Improvement_YieldChange()@plt>
    0x22010be: mov    rax,QWORD PTR [r14]
    0x22010c1: xor    esi,esi
    0x22010c3: mov    rdi,r14
    0x22010c6: call   QWORD PTR [rax+0xf8]
    0x22010cc: mov    rdi,rbx
    0x22010cf: mov    esi,eax
    0x22010d1: call   1f1bd00 <GameCore::Definition::Improvement_YieldChange::SetDatabaseRowId(int)@plt>
    0x22010d6: mov    rax,QWORD PTR [r14]
    0x22010d9: mov    esi,0x1
    0x22010de: mov    rdi,r14
    0x22010e1: call   QWORD PTR [rax+0xe8]
    0x22010e7: mov    rdi,rbx
    0x22010ea: mov    rsi,rax
    0x22010ed: call   1e46680 <GameCore::Definition::Improvement_YieldChange::SetImprovementType(char const*)@plt>
    0x22010f2: mov    rax,QWORD PTR [r14]
    0x22010f5: mov    esi,0x2
    0x22010fa: mov    rdi,r14
    0x22010fd: call   QWORD PTR [rax+0xf8]
    0x2201103: mov    rdi,rbx
    0x2201106: mov    esi,eax
    0x2201108: call   1f8a530 <GameCore::Definition::Improvement_YieldChange::SetYieldChange(int)@plt>
    0x220110d: mov    rax,QWORD PTR [r14]
    0x2201110: mov    esi,0x3
    0x2201115: mov    rdi,r14
    0x2201118: call   QWORD PTR [rax+0xe8]
    0x220111e: mov    rdi,rbx
    0x2201121: mov    rsi,rax
    0x2201124: call   1ebe290 <GameCore::Definition::Improvement_YieldChange::SetYieldType(char const*)@plt>
    0x2201129: mov    rax,rbx
    0x220112c: add    rsp,0x8
    0x2201130: pop    rbx
    0x2201131: pop    r14
    0x2201133: ret
    0x2201134: mov    r14,rax
    0x2201137: mov    rdi,rbx
    0x220113a: call   1e79f60 <operator delete(void*)@plt>
    0x220113f: mov    rdi,r14
    0x2201142: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2201090);
}

// XP2 pending 0x2201150
const char * Improvement_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201150: lea    rax,[rip+0xc3c6d0]        # 2e3d827 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7c07>
    0x2201157: ret
    */
    xp2::unimplemented(0x2201150);
}

// XP2 pending 0x2201160
const char * Improvement_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201160: lea    rax,[rip+0xc3c6ee]        # 2e3d855 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7c35>
    0x2201167: ret
    */
    xp2::unimplemented(0x2201160);
}

} // namespace xp2::GameCore::Definition
