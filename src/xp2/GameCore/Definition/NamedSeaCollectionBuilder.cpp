#include "xp2/GameCore/Definition/NamedSeaCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2204330
GameCore::Definition::NamedSea * NamedSeaCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204330: push   r14
    0x2204332: push   rbx
    0x2204333: push   rax
    0x2204334: mov    r14,rdi
    0x2204337: mov    edi,0x48
    0x220433c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204341: mov    rbx,rax
    0x2204344: xorps  xmm0,xmm0
    0x2204347: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220434b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220434f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2204353: movaps XMMWORD PTR [rbx],xmm0
    0x2204356: mov    QWORD PTR [rbx+0x40],0x0
    0x220435e: mov    rdi,rbx
    0x2204361: call   1f35040 <GameCore::Definition::NamedSea::NamedSea()@plt>
    0x2204366: mov    rax,QWORD PTR [r14]
    0x2204369: xor    esi,esi
    0x220436b: mov    rdi,r14
    0x220436e: call   QWORD PTR [rax+0xf8]
    0x2204374: mov    rdi,rbx
    0x2204377: mov    esi,eax
    0x2204379: call   1f1b7c0 <GameCore::Definition::NamedSea::SetDatabaseRowId(int)@plt>
    0x220437e: mov    rax,QWORD PTR [r14]
    0x2204381: mov    esi,0x1
    0x2204386: mov    rdi,r14
    0x2204389: call   QWORD PTR [rax+0xe8]
    0x220438f: mov    rdi,rbx
    0x2204392: mov    rsi,rax
    0x2204395: call   1e5cd70 <GameCore::Definition::NamedSea::SetName(char const*)@plt>
    0x220439a: mov    rax,QWORD PTR [r14]
    0x220439d: mov    esi,0x2
    0x22043a2: mov    rdi,r14
    0x22043a5: call   QWORD PTR [rax+0xe8]
    0x22043ab: mov    rdi,rbx
    0x22043ae: mov    rsi,rax
    0x22043b1: call   1efef20 <GameCore::Definition::NamedSea::SetNamedSeaType(char const*)@plt>
    0x22043b6: mov    rax,rbx
    0x22043b9: add    rsp,0x8
    0x22043bd: pop    rbx
    0x22043be: pop    r14
    0x22043c0: ret
    0x22043c1: mov    r14,rax
    0x22043c4: mov    rdi,rbx
    0x22043c7: call   1e79f60 <operator delete(void*)@plt>
    0x22043cc: mov    rdi,r14
    0x22043cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2204330);
}

// XP2 pending 0x22043e0
const char * NamedSeaCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22043e0: lea    rax,[rip+0xc3a599]        # 2e3e980 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8d60>
    0x22043e7: ret
    */
    xp2::unimplemented(0x22043e0);
}

// XP2 pending 0x22043f0
const char * NamedSeaCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22043f0: lea    rax,[rip+0xc3a5a8]        # 2e3e99f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8d7f>
    0x22043f7: ret
    */
    xp2::unimplemented(0x22043f0);
}

} // namespace xp2::GameCore::Definition
