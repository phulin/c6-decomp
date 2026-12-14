#include "xp2/GameCore/Definition/GovernorPromotionPrereqCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fbe20
GameCore::Definition::GovernorPromotionPrereq * GovernorPromotionPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fbe20: push   r14
    0x21fbe22: push   rbx
    0x21fbe23: push   rax
    0x21fbe24: mov    r14,rdi
    0x21fbe27: mov    edi,0x28
    0x21fbe2c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fbe31: mov    rbx,rax
    0x21fbe34: xorps  xmm0,xmm0
    0x21fbe37: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fbe3b: movaps XMMWORD PTR [rbx],xmm0
    0x21fbe3e: mov    QWORD PTR [rbx+0x20],0x0
    0x21fbe46: mov    rdi,rbx
    0x21fbe49: call   1f9d2f0 <GameCore::Definition::GovernorPromotionPrereq::GovernorPromotionPrereq()@plt>
    0x21fbe4e: mov    rax,QWORD PTR [r14]
    0x21fbe51: xor    esi,esi
    0x21fbe53: mov    rdi,r14
    0x21fbe56: call   QWORD PTR [rax+0xf8]
    0x21fbe5c: mov    rdi,rbx
    0x21fbe5f: mov    esi,eax
    0x21fbe61: call   1f2fd30 <GameCore::Definition::GovernorPromotionPrereq::SetDatabaseRowId(int)@plt>
    0x21fbe66: mov    rax,QWORD PTR [r14]
    0x21fbe69: mov    esi,0x1
    0x21fbe6e: mov    rdi,r14
    0x21fbe71: call   QWORD PTR [rax+0xe8]
    0x21fbe77: mov    rdi,rbx
    0x21fbe7a: mov    rsi,rax
    0x21fbe7d: call   1e02090 <GameCore::Definition::GovernorPromotionPrereq::SetGovernorPromotionType(char const*)@plt>
    0x21fbe82: mov    rax,QWORD PTR [r14]
    0x21fbe85: mov    esi,0x2
    0x21fbe8a: mov    rdi,r14
    0x21fbe8d: call   QWORD PTR [rax+0xe8]
    0x21fbe93: mov    rdi,rbx
    0x21fbe96: mov    rsi,rax
    0x21fbe99: call   1e41ef0 <GameCore::Definition::GovernorPromotionPrereq::SetPrereqGovernorPromotion(char const*)@plt>
    0x21fbe9e: mov    rax,rbx
    0x21fbea1: add    rsp,0x8
    0x21fbea5: pop    rbx
    0x21fbea6: pop    r14
    0x21fbea8: ret
    0x21fbea9: mov    r14,rax
    0x21fbeac: mov    rdi,rbx
    0x21fbeaf: call   1e79f60 <operator delete(void*)@plt>
    0x21fbeb4: mov    rdi,r14
    0x21fbeb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fbe20);
}

// XP2 pending 0x21fbec0
const char * GovernorPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbec0: lea    rax,[rip+0xc3fef6]        # 2e3bdbd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x619d>
    0x21fbec7: ret
    */
    xp2::unimplemented(0x21fbec0);
}

// XP2 pending 0x21fbed0
const char * GovernorPromotionPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbed0: lea    rax,[rip+0xc3ff14]        # 2e3bdeb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x61cb>
    0x21fbed7: ret
    */
    xp2::unimplemented(0x21fbed0);
}

} // namespace xp2::GameCore::Definition
