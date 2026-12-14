#include "xp2/GameCore/Definition/GovernorPromotionSetCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fbf20
GameCore::Definition::GovernorPromotionSet * GovernorPromotionSetCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fbf20: push   r14
    0x21fbf22: push   rbx
    0x21fbf23: push   rax
    0x21fbf24: mov    r14,rdi
    0x21fbf27: mov    edi,0x28
    0x21fbf2c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fbf31: mov    rbx,rax
    0x21fbf34: xorps  xmm0,xmm0
    0x21fbf37: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fbf3b: movaps XMMWORD PTR [rbx],xmm0
    0x21fbf3e: mov    QWORD PTR [rbx+0x20],0x0
    0x21fbf46: mov    rdi,rbx
    0x21fbf49: call   1e00e70 <GameCore::Definition::GovernorPromotionSet::GovernorPromotionSet()@plt>
    0x21fbf4e: mov    rax,QWORD PTR [r14]
    0x21fbf51: xor    esi,esi
    0x21fbf53: mov    rdi,r14
    0x21fbf56: call   QWORD PTR [rax+0xf8]
    0x21fbf5c: mov    rdi,rbx
    0x21fbf5f: mov    esi,eax
    0x21fbf61: call   1e69f70 <GameCore::Definition::GovernorPromotionSet::SetDatabaseRowId(int)@plt>
    0x21fbf66: mov    rax,QWORD PTR [r14]
    0x21fbf69: mov    esi,0x1
    0x21fbf6e: mov    rdi,r14
    0x21fbf71: call   QWORD PTR [rax+0xe8]
    0x21fbf77: mov    rdi,rbx
    0x21fbf7a: mov    rsi,rax
    0x21fbf7d: call   1e20a40 <GameCore::Definition::GovernorPromotionSet::SetGovernorPromotion(char const*)@plt>
    0x21fbf82: mov    rax,QWORD PTR [r14]
    0x21fbf85: mov    esi,0x2
    0x21fbf8a: mov    rdi,r14
    0x21fbf8d: call   QWORD PTR [rax+0xe8]
    0x21fbf93: mov    rdi,rbx
    0x21fbf96: mov    rsi,rax
    0x21fbf99: call   1f50d70 <GameCore::Definition::GovernorPromotionSet::SetGovernorType(char const*)@plt>
    0x21fbf9e: mov    rax,rbx
    0x21fbfa1: add    rsp,0x8
    0x21fbfa5: pop    rbx
    0x21fbfa6: pop    r14
    0x21fbfa8: ret
    0x21fbfa9: mov    r14,rax
    0x21fbfac: mov    rdi,rbx
    0x21fbfaf: call   1e79f60 <operator delete(void*)@plt>
    0x21fbfb4: mov    rdi,r14
    0x21fbfb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fbf20);
}

// XP2 pending 0x21fbfc0
const char * GovernorPromotionSetCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbfc0: lea    rax,[rip+0xc3fe8e]        # 2e3be55 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6235>
    0x21fbfc7: ret
    */
    xp2::unimplemented(0x21fbfc0);
}

// XP2 pending 0x21fbfd0
const char * GovernorPromotionSetCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbfd0: lea    rax,[rip+0xc3fea9]        # 2e3be80 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6260>
    0x21fbfd7: ret
    */
    xp2::unimplemented(0x21fbfd0);
}

} // namespace xp2::GameCore::Definition
