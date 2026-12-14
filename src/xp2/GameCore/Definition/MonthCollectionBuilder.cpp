#include "xp2/GameCore/Definition/MonthCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203440
GameCore::Definition::Month * MonthCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203440: push   r14
    0x2203442: push   rbx
    0x2203443: push   rax
    0x2203444: mov    r14,rdi
    0x2203447: mov    edi,0x30
    0x220344c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203451: mov    rbx,rax
    0x2203454: xorps  xmm0,xmm0
    0x2203457: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220345b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220345f: movaps XMMWORD PTR [rbx],xmm0
    0x2203462: mov    rdi,rbx
    0x2203465: call   1e63c30 <GameCore::Definition::Month::Month()@plt>
    0x220346a: mov    rax,QWORD PTR [r14]
    0x220346d: xor    esi,esi
    0x220346f: mov    rdi,r14
    0x2203472: call   QWORD PTR [rax+0xf8]
    0x2203478: mov    rdi,rbx
    0x220347b: mov    esi,eax
    0x220347d: call   1e960b0 <GameCore::Definition::Month::SetDatabaseRowId(int)@plt>
    0x2203482: mov    rax,QWORD PTR [r14]
    0x2203485: mov    esi,0x1
    0x220348a: mov    rdi,r14
    0x220348d: call   QWORD PTR [rax+0xe8]
    0x2203493: mov    rdi,rbx
    0x2203496: mov    rsi,rax
    0x2203499: call   1f01b40 <GameCore::Definition::Month::SetDescription(char const*)@plt>
    0x220349e: mov    rax,QWORD PTR [r14]
    0x22034a1: mov    esi,0x2
    0x22034a6: mov    rdi,r14
    0x22034a9: call   QWORD PTR [rax+0xe8]
    0x22034af: mov    rdi,rbx
    0x22034b2: mov    rsi,rax
    0x22034b5: call   1e1c630 <GameCore::Definition::Month::SetMonthType(char const*)@plt>
    0x22034ba: mov    rax,rbx
    0x22034bd: add    rsp,0x8
    0x22034c1: pop    rbx
    0x22034c2: pop    r14
    0x22034c4: ret
    0x22034c5: mov    r14,rax
    0x22034c8: mov    rdi,rbx
    0x22034cb: call   1e79f60 <operator delete(void*)@plt>
    0x22034d0: mov    rdi,r14
    0x22034d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203440);
}

// XP2 pending 0x22034e0
const char * MonthCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22034e0: lea    rax,[rip+0xc3ae6d]        # 2e3e354 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8734>
    0x22034e7: ret
    */
    xp2::unimplemented(0x22034e0);
}

// XP2 pending 0x22034f0
const char * MonthCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22034f0: lea    rax,[rip+0xc3ae79]        # 2e3e370 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8750>
    0x22034f7: ret
    */
    xp2::unimplemented(0x22034f0);
}

} // namespace xp2::GameCore::Definition
