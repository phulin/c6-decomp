#include "xp2/GameCore/Definition/RandomAgendaEraTagCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207ff0
GameCore::Definition::RandomAgendaEraTag * RandomAgendaEraTagCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207ff0: push   r14
    0x2207ff2: push   rbx
    0x2207ff3: push   rax
    0x2207ff4: mov    r14,rdi
    0x2207ff7: mov    edi,0x28
    0x2207ffc: call   1e72570 <operator new(unsigned long)@plt>
    0x2208001: mov    rbx,rax
    0x2208004: xorps  xmm0,xmm0
    0x2208007: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220800b: movaps XMMWORD PTR [rbx],xmm0
    0x220800e: mov    QWORD PTR [rbx+0x20],0x0
    0x2208016: mov    rdi,rbx
    0x2208019: call   1f78930 <GameCore::Definition::RandomAgendaEraTag::RandomAgendaEraTag()@plt>
    0x220801e: mov    rax,QWORD PTR [r14]
    0x2208021: xor    esi,esi
    0x2208023: mov    rdi,r14
    0x2208026: call   QWORD PTR [rax+0xf8]
    0x220802c: mov    rdi,rbx
    0x220802f: mov    esi,eax
    0x2208031: call   1e6bc70 <GameCore::Definition::RandomAgendaEraTag::SetDatabaseRowId(int)@plt>
    0x2208036: mov    rax,QWORD PTR [r14]
    0x2208039: mov    esi,0x1
    0x220803e: mov    rdi,r14
    0x2208041: call   QWORD PTR [rax+0xe8]
    0x2208047: mov    rdi,rbx
    0x220804a: mov    rsi,rax
    0x220804d: call   1f4ba60 <GameCore::Definition::RandomAgendaEraTag::SetAgendaTag(char const*)@plt>
    0x2208052: mov    rax,QWORD PTR [r14]
    0x2208055: mov    esi,0x2
    0x220805a: mov    rdi,r14
    0x220805d: call   QWORD PTR [rax+0xe8]
    0x2208063: mov    rdi,rbx
    0x2208066: mov    rsi,rax
    0x2208069: call   1f5d9a0 <GameCore::Definition::RandomAgendaEraTag::SetEraType(char const*)@plt>
    0x220806e: mov    rax,rbx
    0x2208071: add    rsp,0x8
    0x2208075: pop    rbx
    0x2208076: pop    r14
    0x2208078: ret
    0x2208079: mov    r14,rax
    0x220807c: mov    rdi,rbx
    0x220807f: call   1e79f60 <operator delete(void*)@plt>
    0x2208084: mov    rdi,r14
    0x2208087: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2207ff0);
}

// XP2 pending 0x2208090
const char * RandomAgendaEraTagCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2208090: lea    rax,[rip+0xc379f6]        # 2e3fa8d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9e6d>
    0x2208097: ret
    */
    xp2::unimplemented(0x2208090);
}

// XP2 pending 0x22080a0
const char * RandomAgendaEraTagCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22080a0: lea    rax,[rip+0xc37a0f]        # 2e3fab6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9e96>
    0x22080a7: ret
    */
    xp2::unimplemented(0x22080a0);
}

} // namespace xp2::GameCore::Definition
