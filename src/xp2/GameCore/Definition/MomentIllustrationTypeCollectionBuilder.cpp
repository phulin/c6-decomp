#include "xp2/GameCore/Definition/MomentIllustrationTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203340
GameCore::Definition::MomentIllustrationType * MomentIllustrationTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203340: push   r14
    0x2203342: push   rbx
    0x2203343: push   rax
    0x2203344: mov    r14,rdi
    0x2203347: mov    edi,0x28
    0x220334c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203351: mov    rbx,rax
    0x2203354: xorps  xmm0,xmm0
    0x2203357: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220335b: movaps XMMWORD PTR [rbx],xmm0
    0x220335e: mov    QWORD PTR [rbx+0x20],0x0
    0x2203366: mov    rdi,rbx
    0x2203369: call   1f6f890 <GameCore::Definition::MomentIllustrationType::MomentIllustrationType()@plt>
    0x220336e: mov    rax,QWORD PTR [r14]
    0x2203371: xor    esi,esi
    0x2203373: mov    rdi,r14
    0x2203376: call   QWORD PTR [rax+0xf8]
    0x220337c: mov    rdi,rbx
    0x220337f: mov    esi,eax
    0x2203381: call   1f76cd0 <GameCore::Definition::MomentIllustrationType::SetDatabaseRowId(int)@plt>
    0x2203386: mov    rax,QWORD PTR [r14]
    0x2203389: mov    esi,0x1
    0x220338e: mov    rdi,r14
    0x2203391: call   QWORD PTR [rax+0xe8]
    0x2203397: mov    rdi,rbx
    0x220339a: mov    rsi,rax
    0x220339d: call   1f1ed40 <GameCore::Definition::MomentIllustrationType::SetMomentIllustrationType(char const*)@plt>
    0x22033a2: mov    rax,rbx
    0x22033a5: add    rsp,0x8
    0x22033a9: pop    rbx
    0x22033aa: pop    r14
    0x22033ac: ret
    0x22033ad: mov    r14,rax
    0x22033b0: mov    rdi,rbx
    0x22033b3: call   1e79f60 <operator delete(void*)@plt>
    0x22033b8: mov    rdi,r14
    0x22033bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203340);
}

// XP2 pending 0x22033c0
const char * MomentIllustrationTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22033c0: lea    rax,[rip+0xc3af0f]        # 2e3e2d6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x86b6>
    0x22033c7: ret
    */
    xp2::unimplemented(0x22033c0);
}

// XP2 pending 0x22033d0
const char * MomentIllustrationTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22033d0: lea    rax,[rip+0xc3af2c]        # 2e3e303 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x86e3>
    0x22033d7: ret
    */
    xp2::unimplemented(0x22033d0);
}

} // namespace xp2::GameCore::Definition
