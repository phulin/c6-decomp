#include "xp2/GameCore/Definition/DiplomaticStartStateCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f3310
GameCore::Definition::DiplomaticStartState * DiplomaticStartStateCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3310: push   r14
    0x21f3312: push   rbx
    0x21f3313: push   rax
    0x21f3314: mov    r14,rdi
    0x21f3317: mov    edi,0x48
    0x21f331c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3321: mov    rbx,rax
    0x21f3324: xorps  xmm0,xmm0
    0x21f3327: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f332b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f332f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f3333: movaps XMMWORD PTR [rbx],xmm0
    0x21f3336: mov    QWORD PTR [rbx+0x40],0x0
    0x21f333e: mov    rdi,rbx
    0x21f3341: call   1e3f4e0 <GameCore::Definition::DiplomaticStartState::DiplomaticStartState()@plt>
    0x21f3346: mov    rax,QWORD PTR [r14]
    0x21f3349: xor    esi,esi
    0x21f334b: mov    rdi,r14
    0x21f334e: call   QWORD PTR [rax+0xf8]
    0x21f3354: mov    rdi,rbx
    0x21f3357: mov    esi,eax
    0x21f3359: call   1e7e740 <GameCore::Definition::DiplomaticStartState::SetDatabaseRowId(int)@plt>
    0x21f335e: mov    rax,QWORD PTR [r14]
    0x21f3361: mov    esi,0x1
    0x21f3366: mov    rdi,r14
    0x21f3369: call   QWORD PTR [rax+0xe8]
    0x21f336f: mov    rdi,rbx
    0x21f3372: mov    rsi,rax
    0x21f3375: call   1ed7380 <GameCore::Definition::DiplomaticStartState::SetDiplomaticStateType(char const*)@plt>
    0x21f337a: mov    rax,QWORD PTR [r14]
    0x21f337d: mov    esi,0x2
    0x21f3382: mov    rdi,r14
    0x21f3385: call   QWORD PTR [rax+0xe8]
    0x21f338b: mov    rdi,rbx
    0x21f338e: mov    rsi,rax
    0x21f3391: call   1e0cf20 <GameCore::Definition::DiplomaticStartState::SetOpponentCivLevel(char const*)@plt>
    0x21f3396: mov    rax,QWORD PTR [r14]
    0x21f3399: mov    esi,0x3
    0x21f339e: mov    rdi,r14
    0x21f33a1: call   QWORD PTR [rax+0xe8]
    0x21f33a7: mov    rdi,rbx
    0x21f33aa: mov    rsi,rax
    0x21f33ad: call   1e37500 <GameCore::Definition::DiplomaticStartState::SetPlayerCivLevel(char const*)@plt>
    0x21f33b2: mov    rax,rbx
    0x21f33b5: add    rsp,0x8
    0x21f33b9: pop    rbx
    0x21f33ba: pop    r14
    0x21f33bc: ret
    0x21f33bd: mov    r14,rax
    0x21f33c0: mov    rdi,rbx
    0x21f33c3: call   1e79f60 <operator delete(void*)@plt>
    0x21f33c8: mov    rdi,r14
    0x21f33cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f3310);
}

// XP2 pending 0x21f33d0
const char * DiplomaticStartStateCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f33d0: lea    rax,[rip+0xc45df1]        # 2e391c8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x35a8>
    0x21f33d7: ret
    */
    xp2::unimplemented(0x21f33d0);
}

// XP2 pending 0x21f33e0
const char * DiplomaticStartStateCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f33e0: lea    rax,[rip+0xc45e0c]        # 2e391f3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x35d3>
    0x21f33e7: ret
    */
    xp2::unimplemented(0x21f33e0);
}

} // namespace xp2::GameCore::Definition
