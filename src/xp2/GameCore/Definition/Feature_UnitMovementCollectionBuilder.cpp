#include "xp2/GameCore/Definition/Feature_UnitMovementCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f95b0
GameCore::Definition::Feature_UnitMovement * Feature_UnitMovementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f95b0: push   r14
    0x21f95b2: push   rbx
    0x21f95b3: push   rax
    0x21f95b4: mov    r14,rdi
    0x21f95b7: mov    edi,0x30
    0x21f95bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f95c1: mov    rbx,rax
    0x21f95c4: xorps  xmm0,xmm0
    0x21f95c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f95cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f95cf: movaps XMMWORD PTR [rbx],xmm0
    0x21f95d2: mov    rdi,rbx
    0x21f95d5: call   1e2c3f0 <GameCore::Definition::Feature_UnitMovement::Feature_UnitMovement()@plt>
    0x21f95da: mov    rax,QWORD PTR [r14]
    0x21f95dd: xor    esi,esi
    0x21f95df: mov    rdi,r14
    0x21f95e2: call   QWORD PTR [rax+0xf8]
    0x21f95e8: mov    rdi,rbx
    0x21f95eb: mov    esi,eax
    0x21f95ed: call   1e6e3f0 <GameCore::Definition::Feature_UnitMovement::SetDatabaseRowId(int)@plt>
    0x21f95f2: mov    rax,QWORD PTR [r14]
    0x21f95f5: mov    esi,0x1
    0x21f95fa: mov    rdi,r14
    0x21f95fd: call   QWORD PTR [rax+0xf0]
    0x21f9603: movzx  esi,al
    0x21f9606: mov    rdi,rbx
    0x21f9609: call   1fada20 <GameCore::Definition::Feature_UnitMovement::SetIsAllowDestination(bool)@plt>
    0x21f960e: mov    rax,QWORD PTR [r14]
    0x21f9611: mov    esi,0x2
    0x21f9616: mov    rdi,r14
    0x21f9619: call   QWORD PTR [rax+0xf0]
    0x21f961f: movzx  esi,al
    0x21f9622: mov    rdi,rbx
    0x21f9625: call   1e79b80 <GameCore::Definition::Feature_UnitMovement::SetIsAllowPassthrough(bool)@plt>
    0x21f962a: mov    rax,QWORD PTR [r14]
    0x21f962d: mov    esi,0x3
    0x21f9632: mov    rdi,r14
    0x21f9635: call   QWORD PTR [rax+0xe8]
    0x21f963b: mov    rdi,rbx
    0x21f963e: mov    rsi,rax
    0x21f9641: call   1f4ef00 <GameCore::Definition::Feature_UnitMovement::SetFeatureType(char const*)@plt>
    0x21f9646: mov    rax,rbx
    0x21f9649: add    rsp,0x8
    0x21f964d: pop    rbx
    0x21f964e: pop    r14
    0x21f9650: ret
    0x21f9651: mov    r14,rax
    0x21f9654: mov    rdi,rbx
    0x21f9657: call   1e79f60 <operator delete(void*)@plt>
    0x21f965c: mov    rdi,r14
    0x21f965f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f95b0);
}

// XP2 pending 0x21f9670
const char * Feature_UnitMovementCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9670: lea    rax,[rip+0xc418cb]        # 2e3af42 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5322>
    0x21f9677: ret
    */
    xp2::unimplemented(0x21f9670);
}

// XP2 pending 0x21f9680
const char * Feature_UnitMovementCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9680: lea    rax,[rip+0xc418e6]        # 2e3af6d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x534d>
    0x21f9687: ret
    */
    xp2::unimplemented(0x21f9680);
}

} // namespace xp2::GameCore::Definition
