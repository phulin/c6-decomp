#include "xp2/GameCore/Definition/ScoringCategoryCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22171c0
GameCore::Definition::ScoringCategory * ScoringCategoryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22171c0: push   r14
    0x22171c2: push   rbx
    0x22171c3: push   rax
    0x22171c4: mov    r14,rdi
    0x22171c7: mov    edi,0x48
    0x22171cc: call   1e72570 <operator new(unsigned long)@plt>
    0x22171d1: mov    rbx,rax
    0x22171d4: xorps  xmm0,xmm0
    0x22171d7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22171db: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22171df: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22171e3: movaps XMMWORD PTR [rbx],xmm0
    0x22171e6: mov    QWORD PTR [rbx+0x40],0x0
    0x22171ee: mov    rdi,rbx
    0x22171f1: call   1f27c00 <GameCore::Definition::ScoringCategory::ScoringCategory()@plt>
    0x22171f6: mov    rax,QWORD PTR [r14]
    0x22171f9: xor    esi,esi
    0x22171fb: mov    rdi,r14
    0x22171fe: call   QWORD PTR [rax+0xf8]
    0x2217204: mov    rdi,rbx
    0x2217207: mov    esi,eax
    0x2217209: call   1f4bec0 <GameCore::Definition::ScoringCategory::SetDatabaseRowId(int)@plt>
    0x221720e: mov    rax,QWORD PTR [r14]
    0x2217211: mov    esi,0x1
    0x2217216: mov    rdi,r14
    0x2217219: call   QWORD PTR [rax+0xe8]
    0x221721f: mov    rdi,rbx
    0x2217222: mov    rsi,rax
    0x2217225: call   1f3a930 <GameCore::Definition::ScoringCategory::SetCategoryType(char const*)@plt>
    0x221722a: mov    rax,QWORD PTR [r14]
    0x221722d: mov    esi,0x2
    0x2217232: mov    rdi,r14
    0x2217235: call   QWORD PTR [rax+0x118]
    0x221723b: mov    rdi,rbx
    0x221723e: call   1f06ea0 <GameCore::Definition::ScoringCategory::SetMultiplier(float)@plt>
    0x2217243: mov    rax,QWORD PTR [r14]
    0x2217246: mov    esi,0x3
    0x221724b: mov    rdi,r14
    0x221724e: call   QWORD PTR [rax+0xe8]
    0x2217254: mov    rdi,rbx
    0x2217257: mov    rsi,rax
    0x221725a: call   1f7e6f0 <GameCore::Definition::ScoringCategory::SetName(char const*)@plt>
    0x221725f: mov    rax,rbx
    0x2217262: add    rsp,0x8
    0x2217266: pop    rbx
    0x2217267: pop    r14
    0x2217269: ret
    0x221726a: mov    r14,rax
    0x221726d: mov    rdi,rbx
    0x2217270: call   1e79f60 <operator delete(void*)@plt>
    0x2217275: mov    rdi,r14
    0x2217278: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22171c0);
}

// XP2 pending 0x2217280
const char * ScoringCategoryCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217280: lea    rax,[rip+0xc2a021]        # 2e412a8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb688>
    0x2217287: ret
    */
    xp2::unimplemented(0x2217280);
}

// XP2 pending 0x2217290
const char * ScoringCategoryCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217290: lea    rax,[rip+0xc2a038]        # 2e412cf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb6af>
    0x2217297: ret
    */
    xp2::unimplemented(0x2217290);
}

} // namespace xp2::GameCore::Definition
