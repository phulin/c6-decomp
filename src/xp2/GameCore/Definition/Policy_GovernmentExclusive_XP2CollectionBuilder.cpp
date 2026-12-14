#include "xp2/GameCore/Definition/Policy_GovernmentExclusive_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22058f0
GameCore::Definition::Policy_GovernmentExclusive_XP2 * Policy_GovernmentExclusive_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22058f0: push   r14
    0x22058f2: push   rbx
    0x22058f3: push   rax
    0x22058f4: mov    rbx,rdi
    0x22058f7: mov    edi,0x38
    0x22058fc: call   1e72570 <operator new(unsigned long)@plt>
    0x2205901: mov    r14,rax
    0x2205904: xorps  xmm0,xmm0
    0x2205907: movaps XMMWORD PTR [r14+0x20],xmm0
    0x220590c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2205911: movaps XMMWORD PTR [r14],xmm0
    0x2205915: mov    QWORD PTR [r14+0x30],0x0
    0x220591d: mov    rdi,r14
    0x2205920: call   1e4ce50 <GameCore::Definition::Policy_GovernmentExclusive_XP2::Policy_GovernmentExclusive_XP2()@plt>
    0x2205925: mov    rax,QWORD PTR [rbx]
    0x2205928: xor    esi,esi
    0x220592a: mov    rdi,rbx
    0x220592d: call   QWORD PTR [rax+0xf8]
    0x2205933: mov    rdi,r14
    0x2205936: mov    esi,eax
    0x2205938: call   1f90e50 <GameCore::Definition::Policy_GovernmentExclusive_XP2::SetDatabaseRowId(int)@plt>
    0x220593d: mov    rax,QWORD PTR [rbx]
    0x2205940: mov    esi,0x1
    0x2205945: mov    rdi,rbx
    0x2205948: call   QWORD PTR [rax+0xd0]
    0x220594e: cmp    eax,0x5
    0x2205951: jne    220595a
    0x2205953: xor    esi,esi
    0x2205955: mov    rdi,r14
    0x2205958: jmp    2205971
    0x220595a: mov    rax,QWORD PTR [rbx]
    0x220595d: mov    esi,0x1
    0x2205962: mov    rdi,rbx
    0x2205965: call   QWORD PTR [rax+0xe8]
    0x220596b: mov    rdi,r14
    0x220596e: mov    rsi,rax
    0x2205971: call   1f42950 <GameCore::Definition::Policy_GovernmentExclusive_XP2::SetGovernmentType(char const*)@plt>
    0x2205976: mov    rax,QWORD PTR [rbx]
    0x2205979: mov    esi,0x2
    0x220597e: mov    rdi,rbx
    0x2205981: call   QWORD PTR [rax+0xd0]
    0x2205987: cmp    eax,0x5
    0x220598a: jne    2205993
    0x220598c: xor    esi,esi
    0x220598e: mov    rdi,r14
    0x2205991: jmp    22059aa
    0x2205993: mov    rax,QWORD PTR [rbx]
    0x2205996: mov    esi,0x2
    0x220599b: mov    rdi,rbx
    0x220599e: call   QWORD PTR [rax+0xe8]
    0x22059a4: mov    rdi,r14
    0x22059a7: mov    rsi,rax
    0x22059aa: call   1f9bd40 <GameCore::Definition::Policy_GovernmentExclusive_XP2::SetPolicyType(char const*)@plt>
    0x22059af: mov    rax,r14
    0x22059b2: add    rsp,0x8
    0x22059b6: pop    rbx
    0x22059b7: pop    r14
    0x22059b9: ret
    0x22059ba: mov    rbx,rax
    0x22059bd: mov    rdi,r14
    0x22059c0: call   1e79f60 <operator delete(void*)@plt>
    0x22059c5: mov    rdi,rbx
    0x22059c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22058f0);
}

// XP2 pending 0x22059d0
const char * Policy_GovernmentExclusive_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22059d0: lea    rax,[rip+0xc39575]        # 2e3ef4c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x932c>
    0x22059d7: ret
    */
    xp2::unimplemented(0x22059d0);
}

// XP2 pending 0x22059e0
const char * Policy_GovernmentExclusive_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22059e0: lea    rax,[rip+0xc3959a]        # 2e3ef81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9361>
    0x22059e7: ret
    */
    xp2::unimplemented(0x22059e0);
}

} // namespace xp2::GameCore::Definition
