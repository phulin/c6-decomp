#include "xp2/GameCore/Definition/PolicyModifierCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2205770
GameCore::Definition::PolicyModifier * PolicyModifierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2205770: push   r14
    0x2205772: push   rbx
    0x2205773: push   rax
    0x2205774: mov    r14,rdi
    0x2205777: mov    edi,0x28
    0x220577c: call   1e72570 <operator new(unsigned long)@plt>
    0x2205781: mov    rbx,rax
    0x2205784: xorps  xmm0,xmm0
    0x2205787: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220578b: movaps XMMWORD PTR [rbx],xmm0
    0x220578e: mov    QWORD PTR [rbx+0x20],0x0
    0x2205796: mov    rdi,rbx
    0x2205799: call   1e84c40 <GameCore::Definition::PolicyModifier::PolicyModifier()@plt>
    0x220579e: mov    rax,QWORD PTR [r14]
    0x22057a1: xor    esi,esi
    0x22057a3: mov    rdi,r14
    0x22057a6: call   QWORD PTR [rax+0xf8]
    0x22057ac: mov    rdi,rbx
    0x22057af: mov    esi,eax
    0x22057b1: call   1e15440 <GameCore::Definition::PolicyModifier::SetDatabaseRowId(int)@plt>
    0x22057b6: mov    rax,QWORD PTR [r14]
    0x22057b9: mov    esi,0x1
    0x22057be: mov    rdi,r14
    0x22057c1: call   QWORD PTR [rax+0xe8]
    0x22057c7: mov    rdi,rbx
    0x22057ca: mov    rsi,rax
    0x22057cd: call   1e09c30 <GameCore::Definition::PolicyModifier::SetModifierId(char const*)@plt>
    0x22057d2: mov    rax,QWORD PTR [r14]
    0x22057d5: mov    esi,0x2
    0x22057da: mov    rdi,r14
    0x22057dd: call   QWORD PTR [rax+0xe8]
    0x22057e3: mov    rdi,rbx
    0x22057e6: mov    rsi,rax
    0x22057e9: call   1e3fa80 <GameCore::Definition::PolicyModifier::SetPolicyType(char const*)@plt>
    0x22057ee: mov    rax,rbx
    0x22057f1: add    rsp,0x8
    0x22057f5: pop    rbx
    0x22057f6: pop    r14
    0x22057f8: ret
    0x22057f9: mov    r14,rax
    0x22057fc: mov    rdi,rbx
    0x22057ff: call   1e79f60 <operator delete(void*)@plt>
    0x2205804: mov    rdi,r14
    0x2205807: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205770);
}

// XP2 pending 0x2205810
const char * PolicyModifierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2205810: lea    rax,[rip+0xc396c7]        # 2e3eede <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x92be>
    0x2205817: ret
    */
    xp2::unimplemented(0x2205810);
}

// XP2 pending 0x2205820
const char * PolicyModifierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2205820: lea    rax,[rip+0xc396dc]        # 2e3ef03 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x92e3>
    0x2205827: ret
    */
    xp2::unimplemented(0x2205820);
}

} // namespace xp2::GameCore::Definition
