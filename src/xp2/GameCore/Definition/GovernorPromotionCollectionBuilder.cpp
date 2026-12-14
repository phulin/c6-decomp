#include "xp2/GameCore/Definition/GovernorPromotionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fb9c0
GameCore::Definition::GovernorPromotion * GovernorPromotionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb9c0: push   r14
    0x21fb9c2: push   rbx
    0x21fb9c3: push   rax
    0x21fb9c4: mov    r14,rdi
    0x21fb9c7: mov    edi,0x78
    0x21fb9cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb9d1: mov    rbx,rax
    0x21fb9d4: xorps  xmm0,xmm0
    0x21fb9d7: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21fb9db: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21fb9df: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21fb9e3: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fb9e7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fb9eb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb9ef: movaps XMMWORD PTR [rbx],xmm0
    0x21fb9f2: mov    QWORD PTR [rbx+0x70],0x0
    0x21fb9fa: mov    rdi,rbx
    0x21fb9fd: call   1f0bd00 <GameCore::Definition::GovernorPromotion::GovernorPromotion()@plt>
    0x21fba02: mov    rax,QWORD PTR [r14]
    0x21fba05: xor    esi,esi
    0x21fba07: mov    rdi,r14
    0x21fba0a: call   QWORD PTR [rax+0xf8]
    0x21fba10: mov    rdi,rbx
    0x21fba13: mov    esi,eax
    0x21fba15: call   1e3fd80 <GameCore::Definition::GovernorPromotion::SetDatabaseRowId(int)@plt>
    0x21fba1a: mov    rax,QWORD PTR [r14]
    0x21fba1d: mov    esi,0x1
    0x21fba22: mov    rdi,r14
    0x21fba25: call   QWORD PTR [rax+0xf0]
    0x21fba2b: movzx  esi,al
    0x21fba2e: mov    rdi,rbx
    0x21fba31: call   1e9b150 <GameCore::Definition::GovernorPromotion::SetIsBaseAbility(bool)@plt>
    0x21fba36: mov    rax,QWORD PTR [r14]
    0x21fba39: mov    esi,0x2
    0x21fba3e: mov    rdi,r14
    0x21fba41: call   QWORD PTR [rax+0xf8]
    0x21fba47: mov    rdi,rbx
    0x21fba4a: mov    esi,eax
    0x21fba4c: call   1e7d050 <GameCore::Definition::GovernorPromotion::SetColumn(int)@plt>
    0x21fba51: mov    rax,QWORD PTR [r14]
    0x21fba54: mov    esi,0x3
    0x21fba59: mov    rdi,r14
    0x21fba5c: call   QWORD PTR [rax+0xe8]
    0x21fba62: mov    rdi,rbx
    0x21fba65: mov    rsi,rax
    0x21fba68: call   1f76a30 <GameCore::Definition::GovernorPromotion::SetDescription(char const*)@plt>
    0x21fba6d: mov    rax,QWORD PTR [r14]
    0x21fba70: mov    esi,0x4
    0x21fba75: mov    rdi,r14
    0x21fba78: call   QWORD PTR [rax+0xe8]
    0x21fba7e: mov    rdi,rbx
    0x21fba81: mov    rsi,rax
    0x21fba84: call   1e2c670 <GameCore::Definition::GovernorPromotion::SetGovernorPromotionType(char const*)@plt>
    0x21fba89: mov    rax,QWORD PTR [r14]
    0x21fba8c: mov    esi,0x5
    0x21fba91: mov    rdi,r14
    0x21fba94: call   QWORD PTR [rax+0xf8]
    0x21fba9a: mov    rdi,rbx
    0x21fba9d: mov    esi,eax
    0x21fba9f: call   1e4eca0 <GameCore::Definition::GovernorPromotion::SetLevel(int)@plt>
    0x21fbaa4: mov    rax,QWORD PTR [r14]
    0x21fbaa7: mov    esi,0x6
    0x21fbaac: mov    rdi,r14
    0x21fbaaf: call   QWORD PTR [rax+0xe8]
    0x21fbab5: mov    rdi,rbx
    0x21fbab8: mov    rsi,rax
    0x21fbabb: call   1f0d540 <GameCore::Definition::GovernorPromotion::SetName(char const*)@plt>
    0x21fbac0: mov    rax,rbx
    0x21fbac3: add    rsp,0x8
    0x21fbac7: pop    rbx
    0x21fbac8: pop    r14
    0x21fbaca: ret
    0x21fbacb: mov    r14,rax
    0x21fbace: mov    rdi,rbx
    0x21fbad1: call   1e79f60 <operator delete(void*)@plt>
    0x21fbad6: mov    rdi,r14
    0x21fbad9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fb9c0);
}

// XP2 pending 0x21fbae0
const char * GovernorPromotionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbae0: lea    rax,[rip+0xc400f9]        # 2e3bbe0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5fc0>
    0x21fbae7: ret
    */
    xp2::unimplemented(0x21fbae0);
}

// XP2 pending 0x21fbaf0
const char * GovernorPromotionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbaf0: lea    rax,[rip+0xc40111]        # 2e3bc08 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5fe8>
    0x21fbaf7: ret
    */
    xp2::unimplemented(0x21fbaf0);
}

} // namespace xp2::GameCore::Definition
