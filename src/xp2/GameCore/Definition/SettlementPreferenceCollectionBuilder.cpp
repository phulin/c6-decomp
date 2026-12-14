#include "xp2/GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217b40
GameCore::Definition::SettlementPreference * SettlementPreferenceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217b40: push   r14
    0x2217b42: push   rbx
    0x2217b43: push   rax
    0x2217b44: mov    r14,rdi
    0x2217b47: mov    edi,0x30
    0x2217b4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2217b51: mov    rbx,rax
    0x2217b54: xorps  xmm0,xmm0
    0x2217b57: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2217b5b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2217b5f: movaps XMMWORD PTR [rbx],xmm0
    0x2217b62: mov    rdi,rbx
    0x2217b65: call   1ec7350 <GameCore::Definition::SettlementPreference::SettlementPreference()@plt>
    0x2217b6a: mov    rax,QWORD PTR [r14]
    0x2217b6d: xor    esi,esi
    0x2217b6f: mov    rdi,r14
    0x2217b72: call   QWORD PTR [rax+0xf8]
    0x2217b78: mov    rdi,rbx
    0x2217b7b: mov    esi,eax
    0x2217b7d: call   1e475f0 <GameCore::Definition::SettlementPreference::SetDatabaseRowId(int)@plt>
    0x2217b82: mov    rax,QWORD PTR [r14]
    0x2217b85: mov    esi,0x1
    0x2217b8a: mov    rdi,r14
    0x2217b8d: call   QWORD PTR [rax+0xd0]
    0x2217b93: cmp    eax,0x5
    0x2217b96: jne    2217b9f
    0x2217b98: xor    esi,esi
    0x2217b9a: mov    rdi,rbx
    0x2217b9d: jmp    2217bb6
    0x2217b9f: mov    rax,QWORD PTR [r14]
    0x2217ba2: mov    esi,0x1
    0x2217ba7: mov    rdi,r14
    0x2217baa: call   QWORD PTR [rax+0xe8]
    0x2217bb0: mov    rdi,rbx
    0x2217bb3: mov    rsi,rax
    0x2217bb6: call   1f65ca0 <GameCore::Definition::SettlementPreference::SetPreferenceType(char const*)@plt>
    0x2217bbb: mov    rax,rbx
    0x2217bbe: add    rsp,0x8
    0x2217bc2: pop    rbx
    0x2217bc3: pop    r14
    0x2217bc5: ret
    0x2217bc6: mov    r14,rax
    0x2217bc9: mov    rdi,rbx
    0x2217bcc: call   1e79f60 <operator delete(void*)@plt>
    0x2217bd1: mov    rdi,r14
    0x2217bd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2217b40);
}

// XP2 pending 0x2217be0
const char * SettlementPreferenceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217be0: lea    rax,[rip+0xc29a41]        # 2e41628 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xba08>
    0x2217be7: ret
    */
    xp2::unimplemented(0x2217be0);
}

// XP2 pending 0x2217bf0
const char * SettlementPreferenceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217bf0: lea    rax,[rip+0xc29a5c]        # 2e41653 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xba33>
    0x2217bf7: ret
    */
    xp2::unimplemented(0x2217bf0);
}

} // namespace xp2::GameCore::Definition
