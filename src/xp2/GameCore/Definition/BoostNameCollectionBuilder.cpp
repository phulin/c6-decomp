#include "xp2/GameCore/Definition/BoostNameCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ec5b0
GameCore::Definition::BoostName * BoostNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ec5b0: push   r14
    0x21ec5b2: push   rbx
    0x21ec5b3: push   rax
    0x21ec5b4: mov    r14,rdi
    0x21ec5b7: mov    edi,0x28
    0x21ec5bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21ec5c1: mov    rbx,rax
    0x21ec5c4: xorps  xmm0,xmm0
    0x21ec5c7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ec5cb: movaps XMMWORD PTR [rbx],xmm0
    0x21ec5ce: mov    QWORD PTR [rbx+0x20],0x0
    0x21ec5d6: mov    rdi,rbx
    0x21ec5d9: call   1ee9c20 <GameCore::Definition::BoostName::BoostName()@plt>
    0x21ec5de: mov    rax,QWORD PTR [r14]
    0x21ec5e1: xor    esi,esi
    0x21ec5e3: mov    rdi,r14
    0x21ec5e6: call   QWORD PTR [rax+0xf8]
    0x21ec5ec: mov    rdi,rbx
    0x21ec5ef: mov    esi,eax
    0x21ec5f1: call   1f82f40 <GameCore::Definition::BoostName::SetDatabaseRowId(int)@plt>
    0x21ec5f6: mov    rax,QWORD PTR [r14]
    0x21ec5f9: mov    esi,0x1
    0x21ec5fe: mov    rdi,r14
    0x21ec601: call   QWORD PTR [rax+0xe8]
    0x21ec607: mov    rdi,rbx
    0x21ec60a: mov    rsi,rax
    0x21ec60d: call   1e1a350 <GameCore::Definition::BoostName::SetBoostType(char const*)@plt>
    0x21ec612: mov    rax,QWORD PTR [r14]
    0x21ec615: mov    esi,0x2
    0x21ec61a: mov    rdi,r14
    0x21ec61d: call   QWORD PTR [rax+0xf8]
    0x21ec623: mov    rdi,rbx
    0x21ec626: mov    esi,eax
    0x21ec628: call   1f85ac0 <GameCore::Definition::BoostName::SetBoostValue(int)@plt>
    0x21ec62d: mov    rax,rbx
    0x21ec630: add    rsp,0x8
    0x21ec634: pop    rbx
    0x21ec635: pop    r14
    0x21ec637: ret
    0x21ec638: mov    r14,rax
    0x21ec63b: mov    rdi,rbx
    0x21ec63e: call   1e79f60 <operator delete(void*)@plt>
    0x21ec643: mov    rdi,r14
    0x21ec646: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ec5b0);
}

// XP2 pending 0x21ec650
const char * BoostNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ec650: lea    rax,[rip+0xc4a9fb]        # 2e37052 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1432>
    0x21ec657: ret
    */
    xp2::unimplemented(0x21ec650);
}

// XP2 pending 0x21ec660
const char * BoostNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ec660: lea    rax,[rip+0xc4aa0b]        # 2e37072 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1452>
    0x21ec667: ret
    */
    xp2::unimplemented(0x21ec660);
}

} // namespace xp2::GameCore::Definition
