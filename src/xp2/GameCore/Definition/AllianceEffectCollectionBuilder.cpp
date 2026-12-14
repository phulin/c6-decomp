#include "xp2/GameCore/Definition/AllianceEffectCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e9070
GameCore::Definition::AllianceEffect * AllianceEffectCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e9070: push   r14
    0x21e9072: push   rbx
    0x21e9073: push   rax
    0x21e9074: mov    rbx,rdi
    0x21e9077: mov    edi,0x40
    0x21e907c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e9081: mov    r14,rax
    0x21e9084: xorps  xmm0,xmm0
    0x21e9087: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21e908c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e9091: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e9096: movaps XMMWORD PTR [r14],xmm0
    0x21e909a: mov    rdi,r14
    0x21e909d: call   1e908e0 <GameCore::Definition::AllianceEffect::AllianceEffect()@plt>
    0x21e90a2: mov    rax,QWORD PTR [rbx]
    0x21e90a5: xor    esi,esi
    0x21e90a7: mov    rdi,rbx
    0x21e90aa: call   QWORD PTR [rax+0xf8]
    0x21e90b0: mov    rdi,r14
    0x21e90b3: mov    esi,eax
    0x21e90b5: call   1f3b2f0 <GameCore::Definition::AllianceEffect::SetDatabaseRowId(int)@plt>
    0x21e90ba: mov    rax,QWORD PTR [rbx]
    0x21e90bd: mov    esi,0x1
    0x21e90c2: mov    rdi,rbx
    0x21e90c5: call   QWORD PTR [rax+0xd0]
    0x21e90cb: cmp    eax,0x5
    0x21e90ce: jne    21e90d7
    0x21e90d0: xor    esi,esi
    0x21e90d2: mov    rdi,r14
    0x21e90d5: jmp    21e90ee
    0x21e90d7: mov    rax,QWORD PTR [rbx]
    0x21e90da: mov    esi,0x1
    0x21e90df: mov    rdi,rbx
    0x21e90e2: call   QWORD PTR [rax+0xe8]
    0x21e90e8: mov    rdi,r14
    0x21e90eb: mov    rsi,rax
    0x21e90ee: call   1e16340 <GameCore::Definition::AllianceEffect::SetAllianceType(char const*)@plt>
    0x21e90f3: mov    rax,QWORD PTR [rbx]
    0x21e90f6: mov    esi,0x2
    0x21e90fb: mov    rdi,rbx
    0x21e90fe: call   QWORD PTR [rax+0xf8]
    0x21e9104: mov    rdi,r14
    0x21e9107: mov    esi,eax
    0x21e9109: call   1ee5360 <GameCore::Definition::AllianceEffect::SetLevelRequirement(int)@plt>
    0x21e910e: mov    rax,QWORD PTR [rbx]
    0x21e9111: mov    esi,0x3
    0x21e9116: mov    rdi,rbx
    0x21e9119: call   QWORD PTR [rax+0xd0]
    0x21e911f: cmp    eax,0x5
    0x21e9122: jne    21e912b
    0x21e9124: xor    esi,esi
    0x21e9126: mov    rdi,r14
    0x21e9129: jmp    21e9142
    0x21e912b: mov    rax,QWORD PTR [rbx]
    0x21e912e: mov    esi,0x3
    0x21e9133: mov    rdi,rbx
    0x21e9136: call   QWORD PTR [rax+0xe8]
    0x21e913c: mov    rdi,r14
    0x21e913f: mov    rsi,rax
    0x21e9142: call   1f41df0 <GameCore::Definition::AllianceEffect::SetModifierID(char const*)@plt>
    0x21e9147: mov    rax,r14
    0x21e914a: add    rsp,0x8
    0x21e914e: pop    rbx
    0x21e914f: pop    r14
    0x21e9151: ret
    0x21e9152: mov    rbx,rax
    0x21e9155: mov    rdi,r14
    0x21e9158: call   1e79f60 <operator delete(void*)@plt>
    0x21e915d: mov    rdi,rbx
    0x21e9160: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9070);
}

// XP2 pending 0x21e9170
const char * AllianceEffectCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e9170: lea    rax,[rip+0xc4d25a]        # 2e363d1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7b1>
    0x21e9177: ret
    */
    xp2::unimplemented(0x21e9170);
}

// XP2 pending 0x21e9180
const char * AllianceEffectCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e9180: lea    rax,[rip+0xc4d26f]        # 2e363f6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7d6>
    0x21e9187: ret
    */
    xp2::unimplemented(0x21e9180);
}

} // namespace xp2::GameCore::Definition
