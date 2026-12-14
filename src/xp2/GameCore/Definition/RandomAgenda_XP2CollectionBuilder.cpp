#include "xp2/GameCore/Definition/RandomAgenda_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2208410
GameCore::Definition::RandomAgenda_XP2 * RandomAgenda_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208410: push   r14
    0x2208412: push   rbx
    0x2208413: push   rax
    0x2208414: mov    r14,rdi
    0x2208417: mov    edi,0x58
    0x220841c: call   1e72570 <operator new(unsigned long)@plt>
    0x2208421: mov    rbx,rax
    0x2208424: xorps  xmm0,xmm0
    0x2208427: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x220842b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220842f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2208433: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2208437: movaps XMMWORD PTR [rbx],xmm0
    0x220843a: mov    QWORD PTR [rbx+0x50],0x0
    0x2208442: mov    rdi,rbx
    0x2208445: call   1f98270 <GameCore::Definition::RandomAgenda_XP2::RandomAgenda_XP2()@plt>
    0x220844a: mov    rax,QWORD PTR [r14]
    0x220844d: xor    esi,esi
    0x220844f: mov    rdi,r14
    0x2208452: call   QWORD PTR [rax+0xf8]
    0x2208458: mov    rdi,rbx
    0x220845b: mov    esi,eax
    0x220845d: call   1e29930 <GameCore::Definition::RandomAgenda_XP2::SetDatabaseRowId(int)@plt>
    0x2208462: mov    rax,QWORD PTR [r14]
    0x2208465: mov    esi,0x1
    0x220846a: mov    rdi,r14
    0x220846d: call   QWORD PTR [rax+0xe8]
    0x2208473: mov    rdi,rbx
    0x2208476: mov    rsi,rax
    0x2208479: call   1ebe080 <GameCore::Definition::RandomAgenda_XP2::SetAgendaTag(char const*)@plt>
    0x220847e: mov    rax,QWORD PTR [r14]
    0x2208481: mov    esi,0x2
    0x2208486: mov    rdi,r14
    0x2208489: call   QWORD PTR [rax+0xe8]
    0x220848f: mov    rdi,rbx
    0x2208492: mov    rsi,rax
    0x2208495: call   1fad860 <GameCore::Definition::RandomAgenda_XP2::SetAgendaType(char const*)@plt>
    0x220849a: mov    rax,QWORD PTR [r14]
    0x220849d: mov    esi,0x3
    0x22084a2: mov    rdi,r14
    0x22084a5: call   QWORD PTR [rax+0xf0]
    0x22084ab: movzx  esi,al
    0x22084ae: mov    rdi,rbx
    0x22084b1: call   1f222c0 <GameCore::Definition::RandomAgenda_XP2::SetIsRequiresReligion(bool)@plt>
    0x22084b6: mov    rax,rbx
    0x22084b9: add    rsp,0x8
    0x22084bd: pop    rbx
    0x22084be: pop    r14
    0x22084c0: ret
    0x22084c1: mov    r14,rax
    0x22084c4: mov    rdi,rbx
    0x22084c7: call   1e79f60 <operator delete(void*)@plt>
    0x22084cc: mov    rdi,r14
    0x22084cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2208410);
}

// XP2 pending 0x22084e0
const char * RandomAgenda_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22084e0: lea    rax,[rip+0xc37722]        # 2e3fc09 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9fe9>
    0x22084e7: ret
    */
    xp2::unimplemented(0x22084e0);
}

// XP2 pending 0x22084f0
const char * RandomAgenda_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22084f0: lea    rax,[rip+0xc37739]        # 2e3fc30 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa010>
    0x22084f7: ret
    */
    xp2::unimplemented(0x22084f0);
}

} // namespace xp2::GameCore::Definition
