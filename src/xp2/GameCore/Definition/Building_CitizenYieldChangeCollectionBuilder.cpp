#include "xp2/GameCore/Definition/Building_CitizenYieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21edc00
GameCore::Definition::Building_CitizenYieldChange * Building_CitizenYieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21edc00: push   r14
    0x21edc02: push   rbx
    0x21edc03: push   rax
    0x21edc04: mov    r14,rdi
    0x21edc07: mov    edi,0x40
    0x21edc0c: call   1e72570 <operator new(unsigned long)@plt>
    0x21edc11: mov    rbx,rax
    0x21edc14: xorps  xmm0,xmm0
    0x21edc17: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21edc1b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21edc1f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21edc23: movaps XMMWORD PTR [rbx],xmm0
    0x21edc26: mov    rdi,rbx
    0x21edc29: call   1f040e0 <GameCore::Definition::Building_CitizenYieldChange::Building_CitizenYieldChange()@plt>
    0x21edc2e: mov    rax,QWORD PTR [r14]
    0x21edc31: xor    esi,esi
    0x21edc33: mov    rdi,r14
    0x21edc36: call   QWORD PTR [rax+0xf8]
    0x21edc3c: mov    rdi,rbx
    0x21edc3f: mov    esi,eax
    0x21edc41: call   1fb1b20 <GameCore::Definition::Building_CitizenYieldChange::SetDatabaseRowId(int)@plt>
    0x21edc46: mov    rax,QWORD PTR [r14]
    0x21edc49: mov    esi,0x1
    0x21edc4e: mov    rdi,r14
    0x21edc51: call   QWORD PTR [rax+0xe8]
    0x21edc57: mov    rdi,rbx
    0x21edc5a: mov    rsi,rax
    0x21edc5d: call   1f10840 <GameCore::Definition::Building_CitizenYieldChange::SetBuildingType(char const*)@plt>
    0x21edc62: mov    rax,QWORD PTR [r14]
    0x21edc65: mov    esi,0x2
    0x21edc6a: mov    rdi,r14
    0x21edc6d: call   QWORD PTR [rax+0xf8]
    0x21edc73: mov    rdi,rbx
    0x21edc76: mov    esi,eax
    0x21edc78: call   1f69670 <GameCore::Definition::Building_CitizenYieldChange::SetYieldChange(int)@plt>
    0x21edc7d: mov    rax,QWORD PTR [r14]
    0x21edc80: mov    esi,0x3
    0x21edc85: mov    rdi,r14
    0x21edc88: call   QWORD PTR [rax+0xe8]
    0x21edc8e: mov    rdi,rbx
    0x21edc91: mov    rsi,rax
    0x21edc94: call   1e06ef0 <GameCore::Definition::Building_CitizenYieldChange::SetYieldType(char const*)@plt>
    0x21edc99: mov    rax,rbx
    0x21edc9c: add    rsp,0x8
    0x21edca0: pop    rbx
    0x21edca1: pop    r14
    0x21edca3: ret
    0x21edca4: mov    r14,rax
    0x21edca7: mov    rdi,rbx
    0x21edcaa: call   1e79f60 <operator delete(void*)@plt>
    0x21edcaf: mov    rdi,r14
    0x21edcb2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21edc00);
}

// XP2 pending 0x21edcc0
const char * Building_CitizenYieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21edcc0: lea    rax,[rip+0xc49920]        # 2e375e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19c7>
    0x21edcc7: ret
    */
    xp2::unimplemented(0x21edcc0);
}

// XP2 pending 0x21edcd0
const char * Building_CitizenYieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21edcd0: lea    rax,[rip+0xc49942]        # 2e37619 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19f9>
    0x21edcd7: ret
    */
    xp2::unimplemented(0x21edcd0);
}

} // namespace xp2::GameCore::Definition
