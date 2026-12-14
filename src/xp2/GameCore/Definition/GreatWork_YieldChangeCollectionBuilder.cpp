#include "xp2/GameCore/Definition/GreatWork_YieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fe2c0
GameCore::Definition::GreatWork_YieldChange * GreatWork_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fe2c0: push   r14
    0x21fe2c2: push   rbx
    0x21fe2c3: push   rax
    0x21fe2c4: mov    r14,rdi
    0x21fe2c7: mov    edi,0x38
    0x21fe2cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fe2d1: mov    rbx,rax
    0x21fe2d4: xorps  xmm0,xmm0
    0x21fe2d7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fe2db: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fe2df: movaps XMMWORD PTR [rbx],xmm0
    0x21fe2e2: mov    QWORD PTR [rbx+0x30],0x0
    0x21fe2ea: mov    rdi,rbx
    0x21fe2ed: call   1f3e9c0 <GameCore::Definition::GreatWork_YieldChange::GreatWork_YieldChange()@plt>
    0x21fe2f2: mov    rax,QWORD PTR [r14]
    0x21fe2f5: xor    esi,esi
    0x21fe2f7: mov    rdi,r14
    0x21fe2fa: call   QWORD PTR [rax+0xf8]
    0x21fe300: mov    rdi,rbx
    0x21fe303: mov    esi,eax
    0x21fe305: call   1f23220 <GameCore::Definition::GreatWork_YieldChange::SetDatabaseRowId(int)@plt>
    0x21fe30a: mov    rax,QWORD PTR [r14]
    0x21fe30d: mov    esi,0x1
    0x21fe312: mov    rdi,r14
    0x21fe315: call   QWORD PTR [rax+0xe8]
    0x21fe31b: mov    rdi,rbx
    0x21fe31e: mov    rsi,rax
    0x21fe321: call   1f459d0 <GameCore::Definition::GreatWork_YieldChange::SetGreatWorkType(char const*)@plt>
    0x21fe326: mov    rax,QWORD PTR [r14]
    0x21fe329: mov    esi,0x2
    0x21fe32e: mov    rdi,r14
    0x21fe331: call   QWORD PTR [rax+0xf8]
    0x21fe337: mov    rdi,rbx
    0x21fe33a: mov    esi,eax
    0x21fe33c: call   1e31590 <GameCore::Definition::GreatWork_YieldChange::SetYieldChange(int)@plt>
    0x21fe341: mov    rax,QWORD PTR [r14]
    0x21fe344: mov    esi,0x3
    0x21fe349: mov    rdi,r14
    0x21fe34c: call   QWORD PTR [rax+0xe8]
    0x21fe352: mov    rdi,rbx
    0x21fe355: mov    rsi,rax
    0x21fe358: call   1e21770 <GameCore::Definition::GreatWork_YieldChange::SetYieldType(char const*)@plt>
    0x21fe35d: mov    rax,rbx
    0x21fe360: add    rsp,0x8
    0x21fe364: pop    rbx
    0x21fe365: pop    r14
    0x21fe367: ret
    0x21fe368: mov    r14,rax
    0x21fe36b: mov    rdi,rbx
    0x21fe36e: call   1e79f60 <operator delete(void*)@plt>
    0x21fe373: mov    rdi,r14
    0x21fe376: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fe2c0);
}

// XP2 pending 0x21fe380
const char * GreatWork_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fe380: lea    rax,[rip+0xc3e610]        # 2e3c997 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6d77>
    0x21fe387: ret
    */
    xp2::unimplemented(0x21fe380);
}

// XP2 pending 0x21fe390
const char * GreatWork_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fe390: lea    rax,[rip+0xc3e62c]        # 2e3c9c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6da3>
    0x21fe397: ret
    */
    xp2::unimplemented(0x21fe390);
}

} // namespace xp2::GameCore::Definition
