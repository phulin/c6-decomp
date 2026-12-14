#include "xp2/GameCore/Definition/MomentIllustrationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203200
GameCore::Definition::MomentIllustration * MomentIllustrationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203200: push   r14
    0x2203202: push   rbx
    0x2203203: push   rax
    0x2203204: mov    r14,rdi
    0x2203207: mov    edi,0x38
    0x220320c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203211: mov    rbx,rax
    0x2203214: xorps  xmm0,xmm0
    0x2203217: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220321b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220321f: movaps XMMWORD PTR [rbx],xmm0
    0x2203222: mov    QWORD PTR [rbx+0x30],0x0
    0x220322a: mov    rdi,rbx
    0x220322d: call   1e43c40 <GameCore::Definition::MomentIllustration::MomentIllustration()@plt>
    0x2203232: mov    rax,QWORD PTR [r14]
    0x2203235: xor    esi,esi
    0x2203237: mov    rdi,r14
    0x220323a: call   QWORD PTR [rax+0xf8]
    0x2203240: mov    rdi,rbx
    0x2203243: mov    esi,eax
    0x2203245: call   1fb68d0 <GameCore::Definition::MomentIllustration::SetDatabaseRowId(int)@plt>
    0x220324a: mov    rax,QWORD PTR [r14]
    0x220324d: mov    esi,0x1
    0x2203252: mov    rdi,r14
    0x2203255: call   QWORD PTR [rax+0xe8]
    0x220325b: mov    rdi,rbx
    0x220325e: mov    rsi,rax
    0x2203261: call   1e58dc0 <GameCore::Definition::MomentIllustration::SetGameDataType(char const*)@plt>
    0x2203266: mov    rax,QWORD PTR [r14]
    0x2203269: mov    esi,0x2
    0x220326e: mov    rdi,r14
    0x2203271: call   QWORD PTR [rax+0xe8]
    0x2203277: mov    rdi,rbx
    0x220327a: mov    rsi,rax
    0x220327d: call   1f14320 <GameCore::Definition::MomentIllustration::SetMomentDataType(char const*)@plt>
    0x2203282: mov    rax,QWORD PTR [r14]
    0x2203285: mov    esi,0x3
    0x220328a: mov    rdi,r14
    0x220328d: call   QWORD PTR [rax+0xe8]
    0x2203293: mov    rdi,rbx
    0x2203296: mov    rsi,rax
    0x2203299: call   1fa5350 <GameCore::Definition::MomentIllustration::SetMomentIllustrationType(char const*)@plt>
    0x220329e: mov    rax,QWORD PTR [r14]
    0x22032a1: mov    esi,0x4
    0x22032a6: mov    rdi,r14
    0x22032a9: call   QWORD PTR [rax+0xe8]
    0x22032af: mov    rdi,rbx
    0x22032b2: mov    rsi,rax
    0x22032b5: call   1f5b360 <GameCore::Definition::MomentIllustration::SetTexture(char const*)@plt>
    0x22032ba: mov    rax,rbx
    0x22032bd: add    rsp,0x8
    0x22032c1: pop    rbx
    0x22032c2: pop    r14
    0x22032c4: ret
    0x22032c5: mov    r14,rax
    0x22032c8: mov    rdi,rbx
    0x22032cb: call   1e79f60 <operator delete(void*)@plt>
    0x22032d0: mov    rdi,r14
    0x22032d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203200);
}

// XP2 pending 0x22032e0
const char * MomentIllustrationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22032e0: lea    rax,[rip+0xc3af52]        # 2e3e239 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8619>
    0x22032e7: ret
    */
    xp2::unimplemented(0x22032e0);
}

// XP2 pending 0x22032f0
const char * MomentIllustrationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22032f0: lea    rax,[rip+0xc3af6b]        # 2e3e262 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8642>
    0x22032f7: ret
    */
    xp2::unimplemented(0x22032f0);
}

} // namespace xp2::GameCore::Definition
