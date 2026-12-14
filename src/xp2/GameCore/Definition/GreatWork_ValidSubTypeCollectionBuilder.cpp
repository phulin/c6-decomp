#include "xp2/GameCore/Definition/GreatWork_ValidSubTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fe1a0
GameCore::Definition::GreatWork_ValidSubType * GreatWork_ValidSubTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fe1a0: push   r14
    0x21fe1a2: push   rbx
    0x21fe1a3: push   rax
    0x21fe1a4: mov    r14,rdi
    0x21fe1a7: mov    edi,0x40
    0x21fe1ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21fe1b1: mov    rbx,rax
    0x21fe1b4: xorps  xmm0,xmm0
    0x21fe1b7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fe1bb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fe1bf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fe1c3: movaps XMMWORD PTR [rbx],xmm0
    0x21fe1c6: mov    rdi,rbx
    0x21fe1c9: call   1ec3ee0 <GameCore::Definition::GreatWork_ValidSubType::GreatWork_ValidSubType()@plt>
    0x21fe1ce: mov    rax,QWORD PTR [r14]
    0x21fe1d1: xor    esi,esi
    0x21fe1d3: mov    rdi,r14
    0x21fe1d6: call   QWORD PTR [rax+0xf8]
    0x21fe1dc: mov    rdi,rbx
    0x21fe1df: mov    esi,eax
    0x21fe1e1: call   1f066a0 <GameCore::Definition::GreatWork_ValidSubType::SetDatabaseRowId(int)@plt>
    0x21fe1e6: mov    rax,QWORD PTR [r14]
    0x21fe1e9: mov    esi,0x1
    0x21fe1ee: mov    rdi,r14
    0x21fe1f1: call   QWORD PTR [rax+0xe8]
    0x21fe1f7: mov    rdi,rbx
    0x21fe1fa: mov    rsi,rax
    0x21fe1fd: call   1ee5670 <GameCore::Definition::GreatWork_ValidSubType::SetGreatWorkObjectType(char const*)@plt>
    0x21fe202: mov    rax,QWORD PTR [r14]
    0x21fe205: mov    esi,0x2
    0x21fe20a: mov    rdi,r14
    0x21fe20d: call   QWORD PTR [rax+0xe8]
    0x21fe213: mov    rdi,rbx
    0x21fe216: mov    rsi,rax
    0x21fe219: call   1e240d0 <GameCore::Definition::GreatWork_ValidSubType::SetGreatWorkSlotType(char const*)@plt>
    0x21fe21e: mov    rax,rbx
    0x21fe221: add    rsp,0x8
    0x21fe225: pop    rbx
    0x21fe226: pop    r14
    0x21fe228: ret
    0x21fe229: mov    r14,rax
    0x21fe22c: mov    rdi,rbx
    0x21fe22f: call   1e79f60 <operator delete(void*)@plt>
    0x21fe234: mov    rdi,r14
    0x21fe237: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fe1a0);
}

// XP2 pending 0x21fe240
const char * GreatWork_ValidSubTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fe240: lea    rax,[rip+0xc3e6c2]        # 2e3c909 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6ce9>
    0x21fe247: ret
    */
    xp2::unimplemented(0x21fe240);
}

// XP2 pending 0x21fe250
const char * GreatWork_ValidSubTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fe250: lea    rax,[rip+0xc3e6df]        # 2e3c936 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6d16>
    0x21fe257: ret
    */
    xp2::unimplemented(0x21fe250);
}

} // namespace xp2::GameCore::Definition
