#include "xp2/GameCore/Definition/GovernorModifiersCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fb880
GameCore::Definition::GovernorModifiers * GovernorModifiersCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb880: push   r14
    0x21fb882: push   rbx
    0x21fb883: push   rax
    0x21fb884: mov    r14,rdi
    0x21fb887: mov    edi,0x28
    0x21fb88c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb891: mov    rbx,rax
    0x21fb894: xorps  xmm0,xmm0
    0x21fb897: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb89b: movaps XMMWORD PTR [rbx],xmm0
    0x21fb89e: mov    QWORD PTR [rbx+0x20],0x0
    0x21fb8a6: mov    rdi,rbx
    0x21fb8a9: call   1f1c5c0 <GameCore::Definition::GovernorModifiers::GovernorModifiers()@plt>
    0x21fb8ae: mov    rax,QWORD PTR [r14]
    0x21fb8b1: xor    esi,esi
    0x21fb8b3: mov    rdi,r14
    0x21fb8b6: call   QWORD PTR [rax+0xf8]
    0x21fb8bc: mov    rdi,rbx
    0x21fb8bf: mov    esi,eax
    0x21fb8c1: call   1e04620 <GameCore::Definition::GovernorModifiers::SetDatabaseRowId(int)@plt>
    0x21fb8c6: mov    rax,QWORD PTR [r14]
    0x21fb8c9: mov    esi,0x1
    0x21fb8ce: mov    rdi,r14
    0x21fb8d1: call   QWORD PTR [rax+0xe8]
    0x21fb8d7: mov    rdi,rbx
    0x21fb8da: mov    rsi,rax
    0x21fb8dd: call   1f4a610 <GameCore::Definition::GovernorModifiers::SetGovernorType(char const*)@plt>
    0x21fb8e2: mov    rax,QWORD PTR [r14]
    0x21fb8e5: mov    esi,0x2
    0x21fb8ea: mov    rdi,r14
    0x21fb8ed: call   QWORD PTR [rax+0xe8]
    0x21fb8f3: mov    rdi,rbx
    0x21fb8f6: mov    rsi,rax
    0x21fb8f9: call   1f8bc50 <GameCore::Definition::GovernorModifiers::SetModifierId(char const*)@plt>
    0x21fb8fe: mov    rax,rbx
    0x21fb901: add    rsp,0x8
    0x21fb905: pop    rbx
    0x21fb906: pop    r14
    0x21fb908: ret
    0x21fb909: mov    r14,rax
    0x21fb90c: mov    rdi,rbx
    0x21fb90f: call   1e79f60 <operator delete(void*)@plt>
    0x21fb914: mov    rdi,r14
    0x21fb917: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fb880);
}

// XP2 pending 0x21fb920
const char * GovernorModifiersCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb920: lea    rax,[rip+0xc40245]        # 2e3bb6c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5f4c>
    0x21fb927: ret
    */
    xp2::unimplemented(0x21fb920);
}

// XP2 pending 0x21fb930
const char * GovernorModifiersCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb930: lea    rax,[rip+0xc4025c]        # 2e3bb93 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5f73>
    0x21fb937: ret
    */
    xp2::unimplemented(0x21fb930);
}

} // namespace xp2::GameCore::Definition
