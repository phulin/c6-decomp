#include "xp2/GameCore/Definition/GovernorReplaceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fc020
GameCore::Definition::GovernorReplace * GovernorReplaceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fc020: push   r14
    0x21fc022: push   rbx
    0x21fc023: push   rax
    0x21fc024: mov    r14,rdi
    0x21fc027: mov    edi,0x38
    0x21fc02c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fc031: mov    rbx,rax
    0x21fc034: xorps  xmm0,xmm0
    0x21fc037: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fc03b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fc03f: movaps XMMWORD PTR [rbx],xmm0
    0x21fc042: mov    QWORD PTR [rbx+0x30],0x0
    0x21fc04a: mov    rdi,rbx
    0x21fc04d: call   1e20690 <GameCore::Definition::GovernorReplace::GovernorReplace()@plt>
    0x21fc052: mov    rax,QWORD PTR [r14]
    0x21fc055: xor    esi,esi
    0x21fc057: mov    rdi,r14
    0x21fc05a: call   QWORD PTR [rax+0xf8]
    0x21fc060: mov    rdi,rbx
    0x21fc063: mov    esi,eax
    0x21fc065: call   1fb51a0 <GameCore::Definition::GovernorReplace::SetDatabaseRowId(int)@plt>
    0x21fc06a: mov    rax,QWORD PTR [r14]
    0x21fc06d: mov    esi,0x1
    0x21fc072: mov    rdi,r14
    0x21fc075: call   QWORD PTR [rax+0xe8]
    0x21fc07b: mov    rdi,rbx
    0x21fc07e: mov    rsi,rax
    0x21fc081: call   1e28200 <GameCore::Definition::GovernorReplace::SetReplacesGovernorType(char const*)@plt>
    0x21fc086: mov    rax,QWORD PTR [r14]
    0x21fc089: mov    esi,0x2
    0x21fc08e: mov    rdi,r14
    0x21fc091: call   QWORD PTR [rax+0xe8]
    0x21fc097: mov    rdi,rbx
    0x21fc09a: mov    rsi,rax
    0x21fc09d: call   1f52de0 <GameCore::Definition::GovernorReplace::SetUniqueGovernorType(char const*)@plt>
    0x21fc0a2: mov    rax,rbx
    0x21fc0a5: add    rsp,0x8
    0x21fc0a9: pop    rbx
    0x21fc0aa: pop    r14
    0x21fc0ac: ret
    0x21fc0ad: mov    r14,rax
    0x21fc0b0: mov    rdi,rbx
    0x21fc0b3: call   1e79f60 <operator delete(void*)@plt>
    0x21fc0b8: mov    rdi,r14
    0x21fc0bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fc020);
}

// XP2 pending 0x21fc0c0
const char * GovernorReplaceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fc0c0: lea    rax,[rip+0xc3fe11]        # 2e3bed8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x62b8>
    0x21fc0c7: ret
    */
    xp2::unimplemented(0x21fc0c0);
}

// XP2 pending 0x21fc0d0
const char * GovernorReplaceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fc0d0: lea    rax,[rip+0xc3fe27]        # 2e3befe <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x62de>
    0x21fc0d7: ret
    */
    xp2::unimplemented(0x21fc0d0);
}

} // namespace xp2::GameCore::Definition
