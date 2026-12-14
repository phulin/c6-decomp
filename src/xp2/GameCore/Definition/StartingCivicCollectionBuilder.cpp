#include "xp2/GameCore/Definition/StartingCivicCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22189e0
GameCore::Definition::StartingCivic * StartingCivicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22189e0: push   r14
    0x22189e2: push   rbx
    0x22189e3: push   rax
    0x22189e4: mov    r14,rdi
    0x22189e7: mov    edi,0x38
    0x22189ec: call   1e72570 <operator new(unsigned long)@plt>
    0x22189f1: mov    rbx,rax
    0x22189f4: xorps  xmm0,xmm0
    0x22189f7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22189fb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22189ff: movaps XMMWORD PTR [rbx],xmm0
    0x2218a02: mov    QWORD PTR [rbx+0x30],0x0
    0x2218a0a: mov    rdi,rbx
    0x2218a0d: call   1e95a30 <GameCore::Definition::StartingCivic::StartingCivic()@plt>
    0x2218a12: mov    rax,QWORD PTR [r14]
    0x2218a15: xor    esi,esi
    0x2218a17: mov    rdi,r14
    0x2218a1a: call   QWORD PTR [rax+0xf8]
    0x2218a20: mov    rdi,rbx
    0x2218a23: mov    esi,eax
    0x2218a25: call   1ec4ee0 <GameCore::Definition::StartingCivic::SetDatabaseRowId(int)@plt>
    0x2218a2a: mov    rax,QWORD PTR [r14]
    0x2218a2d: mov    esi,0x1
    0x2218a32: mov    rdi,r14
    0x2218a35: call   QWORD PTR [rax+0xe8]
    0x2218a3b: mov    rdi,rbx
    0x2218a3e: mov    rsi,rax
    0x2218a41: call   1f80cb0 <GameCore::Definition::StartingCivic::SetCivic(char const*)@plt>
    0x2218a46: mov    rax,QWORD PTR [r14]
    0x2218a49: mov    esi,0x2
    0x2218a4e: mov    rdi,r14
    0x2218a51: call   QWORD PTR [rax+0xe8]
    0x2218a57: mov    rdi,rbx
    0x2218a5a: mov    rsi,rax
    0x2218a5d: call   1f7a770 <GameCore::Definition::StartingCivic::SetEra(char const*)@plt>
    0x2218a62: mov    rax,rbx
    0x2218a65: add    rsp,0x8
    0x2218a69: pop    rbx
    0x2218a6a: pop    r14
    0x2218a6c: ret
    0x2218a6d: mov    r14,rax
    0x2218a70: mov    rdi,rbx
    0x2218a73: call   1e79f60 <operator delete(void*)@plt>
    0x2218a78: mov    rdi,r14
    0x2218a7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22189e0);
}

// XP2 pending 0x2218a80
const char * StartingCivicCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218a80: lea    rax,[rip+0xc291d4]        # 2e41c5b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc03b>
    0x2218a87: ret
    */
    xp2::unimplemented(0x2218a80);
}

// XP2 pending 0x2218a90
const char * StartingCivicCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218a90: lea    rax,[rip+0xc291e8]        # 2e41c7f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc05f>
    0x2218a97: ret
    */
    xp2::unimplemented(0x2218a90);
}

} // namespace xp2::GameCore::Definition
