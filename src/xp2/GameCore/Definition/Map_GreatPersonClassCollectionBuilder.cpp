#include "xp2/GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2202460
GameCore::Definition::Map_GreatPersonClass * Map_GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2202460: push   r14
    0x2202462: push   rbx
    0x2202463: sub    rsp,0x18
    0x2202467: mov    rbx,rdi
    0x220246a: mov    edi,0x40
    0x220246f: call   1e72570 <operator new(unsigned long)@plt>
    0x2202474: mov    r14,rax
    0x2202477: xorps  xmm0,xmm0
    0x220247a: movaps XMMWORD PTR [r14+0x30],xmm0
    0x220247f: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2202484: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2202489: movaps XMMWORD PTR [r14],xmm0
    0x220248d: mov    rdi,r14
    0x2202490: call   1eff580 <GameCore::Definition::Map_GreatPersonClass::Map_GreatPersonClass()@plt>
    0x2202495: mov    rax,QWORD PTR [rbx]
    0x2202498: xor    esi,esi
    0x220249a: mov    rdi,rbx
    0x220249d: call   QWORD PTR [rax+0xf8]
    0x22024a3: mov    rdi,r14
    0x22024a6: mov    esi,eax
    0x22024a8: call   1f8d830 <GameCore::Definition::Map_GreatPersonClass::SetDatabaseRowId(int)@plt>
    0x22024ad: mov    rax,QWORD PTR [rbx]
    0x22024b0: mov    esi,0x1
    0x22024b5: mov    rdi,rbx
    0x22024b8: call   QWORD PTR [rax+0xe8]
    0x22024be: mov    rdi,r14
    0x22024c1: mov    rsi,rax
    0x22024c4: call   1f37120 <GameCore::Definition::Map_GreatPersonClass::SetGreatPersonClassType(char const*)@plt>
    0x22024c9: mov    rax,QWORD PTR [rbx]
    0x22024cc: mov    esi,0x2
    0x22024d1: mov    rdi,rbx
    0x22024d4: call   QWORD PTR [rax+0xe8]
    0x22024da: mov    rdi,r14
    0x22024dd: mov    rsi,rax
    0x22024e0: call   1e7a5a0 <GameCore::Definition::Map_GreatPersonClass::SetMapSizeType(char const*)@plt>
    0x22024e5: mov    rax,QWORD PTR [rbx]
    0x22024e8: mov    esi,0x3
    0x22024ed: mov    rdi,rbx
    0x22024f0: call   QWORD PTR [rax+0xd0]
    0x22024f6: cmp    eax,0x5
    0x22024f9: jne    2202518
    0x22024fb: mov    QWORD PTR [rsp+0x8],0x0
    0x2202504: lea    rbx,[rsp+0x10]
    0x2202509: lea    rsi,[rsp+0x8]
    0x220250e: mov    rdi,rbx
    0x2202511: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2202516: jmp    220253f
    0x2202518: mov    rax,QWORD PTR [rbx]
    0x220251b: mov    esi,0x3
    0x2202520: mov    rdi,rbx
    0x2202523: call   QWORD PTR [rax+0xf8]
    0x2202529: mov    DWORD PTR [rsp+0x8],eax
    0x220252d: lea    rbx,[rsp+0x10]
    0x2202532: lea    rsi,[rsp+0x8]
    0x2202537: mov    rdi,rbx
    0x220253a: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x220253f: mov    rdi,r14
    0x2202542: mov    rsi,rbx
    0x2202545: call   1e52780 <GameCore::Definition::Map_GreatPersonClass::SetMaxWorldInstances(GameCore::Optional<int> const&)@plt>
    0x220254a: mov    rax,r14
    0x220254d: add    rsp,0x18
    0x2202551: pop    rbx
    0x2202552: pop    r14
    0x2202554: ret
    0x2202555: mov    rbx,rax
    0x2202558: mov    rdi,r14
    0x220255b: call   1e79f60 <operator delete(void*)@plt>
    0x2202560: mov    rdi,rbx
    0x2202563: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2202460);
}

// XP2 pending 0x2202570
const char * Map_GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202570: lea    rax,[rip+0xc3b94e]        # 2e3dec5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x82a5>
    0x2202577: ret
    */
    xp2::unimplemented(0x2202570);
}

// XP2 pending 0x2202580
const char * Map_GreatPersonClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202580: lea    rax,[rip+0xc3b96a]        # 2e3def1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x82d1>
    0x2202587: ret
    */
    xp2::unimplemented(0x2202580);
}

} // namespace xp2::GameCore::Definition
