#include "xp2/GameCore/Definition/NamedDesertCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22037a0
GameCore::Definition::NamedDesert * NamedDesertCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22037a0: push   r14
    0x22037a2: push   rbx
    0x22037a3: push   rax
    0x22037a4: mov    r14,rdi
    0x22037a7: mov    edi,0x48
    0x22037ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22037b1: mov    rbx,rax
    0x22037b4: xorps  xmm0,xmm0
    0x22037b7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22037bb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22037bf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22037c3: movaps XMMWORD PTR [rbx],xmm0
    0x22037c6: mov    QWORD PTR [rbx+0x40],0x0
    0x22037ce: mov    rdi,rbx
    0x22037d1: call   1f0a710 <GameCore::Definition::NamedDesert::NamedDesert()@plt>
    0x22037d6: mov    rax,QWORD PTR [r14]
    0x22037d9: xor    esi,esi
    0x22037db: mov    rdi,r14
    0x22037de: call   QWORD PTR [rax+0xf8]
    0x22037e4: mov    rdi,rbx
    0x22037e7: mov    esi,eax
    0x22037e9: call   1ecf680 <GameCore::Definition::NamedDesert::SetDatabaseRowId(int)@plt>
    0x22037ee: mov    rax,QWORD PTR [r14]
    0x22037f1: mov    esi,0x1
    0x22037f6: mov    rdi,r14
    0x22037f9: call   QWORD PTR [rax+0xe8]
    0x22037ff: mov    rdi,rbx
    0x2203802: mov    rsi,rax
    0x2203805: call   1f0ea70 <GameCore::Definition::NamedDesert::SetName(char const*)@plt>
    0x220380a: mov    rax,QWORD PTR [r14]
    0x220380d: mov    esi,0x2
    0x2203812: mov    rdi,r14
    0x2203815: call   QWORD PTR [rax+0xe8]
    0x220381b: mov    rdi,rbx
    0x220381e: mov    rsi,rax
    0x2203821: call   1ea7bc0 <GameCore::Definition::NamedDesert::SetNamedDesertType(char const*)@plt>
    0x2203826: mov    rax,rbx
    0x2203829: add    rsp,0x8
    0x220382d: pop    rbx
    0x220382e: pop    r14
    0x2203830: ret
    0x2203831: mov    r14,rax
    0x2203834: mov    rdi,rbx
    0x2203837: call   1e79f60 <operator delete(void*)@plt>
    0x220383c: mov    rdi,r14
    0x220383f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22037a0);
}

// XP2 pending 0x2203850
const char * NamedDesertCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203850: lea    rax,[rip+0xc3ac7b]        # 2e3e4d2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x88b2>
    0x2203857: ret
    */
    xp2::unimplemented(0x2203850);
}

// XP2 pending 0x2203860
const char * NamedDesertCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203860: lea    rax,[rip+0xc3ac8d]        # 2e3e4f4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x88d4>
    0x2203867: ret
    */
    xp2::unimplemented(0x2203860);
}

} // namespace xp2::GameCore::Definition
