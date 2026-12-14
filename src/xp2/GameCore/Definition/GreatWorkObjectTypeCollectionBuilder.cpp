#include "xp2/GameCore/Definition/GreatWorkObjectTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fdb00
GameCore::Definition::GreatWorkObjectType * GreatWorkObjectTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fdb00: push   r14
    0x21fdb02: push   rbx
    0x21fdb03: push   rax
    0x21fdb04: mov    r14,rdi
    0x21fdb07: mov    edi,0x60
    0x21fdb0c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fdb11: mov    rbx,rax
    0x21fdb14: xorps  xmm0,xmm0
    0x21fdb17: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21fdb1b: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21fdb1f: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fdb23: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fdb27: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fdb2b: movaps XMMWORD PTR [rbx],xmm0
    0x21fdb2e: mov    rdi,rbx
    0x21fdb31: call   1e98d60 <GameCore::Definition::GreatWorkObjectType::GreatWorkObjectType()@plt>
    0x21fdb36: mov    rax,QWORD PTR [r14]
    0x21fdb39: xor    esi,esi
    0x21fdb3b: mov    rdi,r14
    0x21fdb3e: call   QWORD PTR [rax+0xf8]
    0x21fdb44: mov    rdi,rbx
    0x21fdb47: mov    esi,eax
    0x21fdb49: call   1f35e80 <GameCore::Definition::GreatWorkObjectType::SetDatabaseRowId(int)@plt>
    0x21fdb4e: mov    rax,QWORD PTR [r14]
    0x21fdb51: mov    esi,0x1
    0x21fdb56: mov    rdi,r14
    0x21fdb59: call   QWORD PTR [rax+0xe8]
    0x21fdb5f: mov    rdi,rbx
    0x21fdb62: mov    rsi,rax
    0x21fdb65: call   1f8b9c0 <GameCore::Definition::GreatWorkObjectType::SetGreatWorkObjectType(char const*)@plt>
    0x21fdb6a: mov    rax,QWORD PTR [r14]
    0x21fdb6d: mov    esi,0x2
    0x21fdb72: mov    rdi,r14
    0x21fdb75: call   QWORD PTR [rax+0xe8]
    0x21fdb7b: mov    rdi,rbx
    0x21fdb7e: mov    rsi,rax
    0x21fdb81: call   1e8a820 <GameCore::Definition::GreatWorkObjectType::SetIconString(char const*)@plt>
    0x21fdb86: mov    rax,QWORD PTR [r14]
    0x21fdb89: mov    esi,0x3
    0x21fdb8e: mov    rdi,r14
    0x21fdb91: call   QWORD PTR [rax+0xe8]
    0x21fdb97: mov    rdi,rbx
    0x21fdb9a: mov    rsi,rax
    0x21fdb9d: call   1edcc60 <GameCore::Definition::GreatWorkObjectType::SetName(char const*)@plt>
    0x21fdba2: mov    rax,QWORD PTR [r14]
    0x21fdba5: mov    esi,0x4
    0x21fdbaa: mov    rdi,r14
    0x21fdbad: call   QWORD PTR [rax+0xe8]
    0x21fdbb3: mov    rdi,rbx
    0x21fdbb6: mov    rsi,rax
    0x21fdbb9: call   1e9d670 <GameCore::Definition::GreatWorkObjectType::SetPseudoYieldType(char const*)@plt>
    0x21fdbbe: mov    rax,QWORD PTR [r14]
    0x21fdbc1: mov    esi,0x5
    0x21fdbc6: mov    rdi,r14
    0x21fdbc9: call   QWORD PTR [rax+0xf8]
    0x21fdbcf: mov    rdi,rbx
    0x21fdbd2: mov    esi,eax
    0x21fdbd4: call   1e904c0 <GameCore::Definition::GreatWorkObjectType::SetValue(int)@plt>
    0x21fdbd9: mov    rax,rbx
    0x21fdbdc: add    rsp,0x8
    0x21fdbe0: pop    rbx
    0x21fdbe1: pop    r14
    0x21fdbe3: ret
    0x21fdbe4: mov    r14,rax
    0x21fdbe7: mov    rdi,rbx
    0x21fdbea: call   1e79f60 <operator delete(void*)@plt>
    0x21fdbef: mov    rdi,r14
    0x21fdbf2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fdb00);
}

// XP2 pending 0x21fdc00
const char * GreatWorkObjectTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fdc00: lea    rax,[rip+0xc3eae3]        # 2e3c6ea <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6aca>
    0x21fdc07: ret
    */
    xp2::unimplemented(0x21fdc00);
}

// XP2 pending 0x21fdc10
const char * GreatWorkObjectTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fdc10: lea    rax,[rip+0xc3eafd]        # 2e3c714 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6af4>
    0x21fdc17: ret
    */
    xp2::unimplemented(0x21fdc10);
}

} // namespace xp2::GameCore::Definition
