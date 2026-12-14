#include "xp2/GameCore/Definition/RandomAgendaInEraCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2208290
GameCore::Definition::RandomAgendaInEra * RandomAgendaInEraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208290: push   r14
    0x2208292: push   rbx
    0x2208293: push   rax
    0x2208294: mov    r14,rdi
    0x2208297: mov    edi,0x58
    0x220829c: call   1e72570 <operator new(unsigned long)@plt>
    0x22082a1: mov    rbx,rax
    0x22082a4: xorps  xmm0,xmm0
    0x22082a7: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x22082ab: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22082af: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22082b3: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22082b7: movaps XMMWORD PTR [rbx],xmm0
    0x22082ba: mov    QWORD PTR [rbx+0x50],0x0
    0x22082c2: mov    rdi,rbx
    0x22082c5: call   1f5c180 <GameCore::Definition::RandomAgendaInEra::RandomAgendaInEra()@plt>
    0x22082ca: mov    rax,QWORD PTR [r14]
    0x22082cd: xor    esi,esi
    0x22082cf: mov    rdi,r14
    0x22082d2: call   QWORD PTR [rax+0xf8]
    0x22082d8: mov    rdi,rbx
    0x22082db: mov    esi,eax
    0x22082dd: call   1e4cd70 <GameCore::Definition::RandomAgendaInEra::SetDatabaseRowId(int)@plt>
    0x22082e2: mov    rax,QWORD PTR [r14]
    0x22082e5: mov    esi,0x1
    0x22082ea: mov    rdi,r14
    0x22082ed: call   QWORD PTR [rax+0xe8]
    0x22082f3: mov    rdi,rbx
    0x22082f6: mov    rsi,rax
    0x22082f9: call   1eed2a0 <GameCore::Definition::RandomAgendaInEra::SetEraType(char const*)@plt>
    0x22082fe: mov    rax,QWORD PTR [r14]
    0x2208301: mov    esi,0x2
    0x2208306: mov    rdi,r14
    0x2208309: call   QWORD PTR [rax+0xf8]
    0x220830f: mov    rdi,rbx
    0x2208312: mov    esi,eax
    0x2208314: call   1f45320 <GameCore::Definition::RandomAgendaInEra::SetNumAgendas(int)@plt>
    0x2208319: mov    rax,QWORD PTR [r14]
    0x220831c: mov    esi,0x3
    0x2208321: mov    rdi,r14
    0x2208324: call   QWORD PTR [rax+0xe8]
    0x220832a: mov    rdi,rbx
    0x220832d: mov    rsi,rax
    0x2208330: call   1f2f330 <GameCore::Definition::RandomAgendaInEra::SetVisibilityType(char const*)@plt>
    0x2208335: mov    rax,rbx
    0x2208338: add    rsp,0x8
    0x220833c: pop    rbx
    0x220833d: pop    r14
    0x220833f: ret
    0x2208340: mov    r14,rax
    0x2208343: mov    rdi,rbx
    0x2208346: call   1e79f60 <operator delete(void*)@plt>
    0x220834b: mov    rdi,r14
    0x220834e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2208290);
}

// XP2 pending 0x2208360
const char * RandomAgendaInEraCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2208360: lea    rax,[rip+0xc37821]        # 2e3fb88 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9f68>
    0x2208367: ret
    */
    xp2::unimplemented(0x2208360);
}

// XP2 pending 0x2208370
const char * RandomAgendaInEraCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2208370: lea    rax,[rip+0xc37839]        # 2e3fbb0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9f90>
    0x2208377: ret
    */
    xp2::unimplemented(0x2208370);
}

} // namespace xp2::GameCore::Definition
