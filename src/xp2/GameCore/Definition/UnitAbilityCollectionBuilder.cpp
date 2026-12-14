#include "xp2/GameCore/Definition/UnitAbilityCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221c2a0
GameCore::Definition::UnitAbility * UnitAbilityCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c2a0: push   r14
    0x221c2a2: push   rbx
    0x221c2a3: push   rax
    0x221c2a4: mov    rbx,rdi
    0x221c2a7: mov    edi,0x68
    0x221c2ac: call   1e72570 <operator new(unsigned long)@plt>
    0x221c2b1: mov    r14,rax
    0x221c2b4: xorps  xmm0,xmm0
    0x221c2b7: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221c2bc: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221c2c1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221c2c6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221c2cb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221c2d0: movaps XMMWORD PTR [r14],xmm0
    0x221c2d4: mov    QWORD PTR [r14+0x60],0x0
    0x221c2dc: mov    rdi,r14
    0x221c2df: call   1ea3620 <GameCore::Definition::UnitAbility::UnitAbility()@plt>
    0x221c2e4: mov    rax,QWORD PTR [rbx]
    0x221c2e7: xor    esi,esi
    0x221c2e9: mov    rdi,rbx
    0x221c2ec: call   QWORD PTR [rax+0xf8]
    0x221c2f2: mov    rdi,r14
    0x221c2f5: mov    esi,eax
    0x221c2f7: call   1ede300 <GameCore::Definition::UnitAbility::SetDatabaseRowId(int)@plt>
    0x221c2fc: mov    rax,QWORD PTR [rbx]
    0x221c2ff: mov    esi,0x1
    0x221c304: mov    rdi,rbx
    0x221c307: call   QWORD PTR [rax+0xd0]
    0x221c30d: cmp    eax,0x5
    0x221c310: jne    221c319
    0x221c312: xor    esi,esi
    0x221c314: mov    rdi,r14
    0x221c317: jmp    221c330
    0x221c319: mov    rax,QWORD PTR [rbx]
    0x221c31c: mov    esi,0x1
    0x221c321: mov    rdi,rbx
    0x221c324: call   QWORD PTR [rax+0xe8]
    0x221c32a: mov    rdi,r14
    0x221c32d: mov    rsi,rax
    0x221c330: call   1ee9600 <GameCore::Definition::UnitAbility::SetDescription(char const*)@plt>
    0x221c335: mov    rax,QWORD PTR [rbx]
    0x221c338: mov    esi,0x2
    0x221c33d: mov    rdi,rbx
    0x221c340: call   QWORD PTR [rax+0xf0]
    0x221c346: movzx  esi,al
    0x221c349: mov    rdi,r14
    0x221c34c: call   1f1f850 <GameCore::Definition::UnitAbility::SetIsInactive(bool)@plt>
    0x221c351: mov    rax,QWORD PTR [rbx]
    0x221c354: mov    esi,0x3
    0x221c359: mov    rdi,rbx
    0x221c35c: call   QWORD PTR [rax+0xd0]
    0x221c362: cmp    eax,0x5
    0x221c365: jne    221c36e
    0x221c367: xor    esi,esi
    0x221c369: mov    rdi,r14
    0x221c36c: jmp    221c385
    0x221c36e: mov    rax,QWORD PTR [rbx]
    0x221c371: mov    esi,0x3
    0x221c376: mov    rdi,rbx
    0x221c379: call   QWORD PTR [rax+0xe8]
    0x221c37f: mov    rdi,r14
    0x221c382: mov    rsi,rax
    0x221c385: call   1e011c0 <GameCore::Definition::UnitAbility::SetName(char const*)@plt>
    0x221c38a: mov    rax,QWORD PTR [rbx]
    0x221c38d: mov    esi,0x4
    0x221c392: mov    rdi,rbx
    0x221c395: call   QWORD PTR [rax+0xf0]
    0x221c39b: movzx  esi,al
    0x221c39e: mov    rdi,r14
    0x221c3a1: call   1e858d0 <GameCore::Definition::UnitAbility::SetIsPermanent(bool)@plt>
    0x221c3a6: mov    rax,QWORD PTR [rbx]
    0x221c3a9: mov    esi,0x5
    0x221c3ae: mov    rdi,rbx
    0x221c3b1: call   QWORD PTR [rax+0xf0]
    0x221c3b7: movzx  esi,al
    0x221c3ba: mov    rdi,r14
    0x221c3bd: call   1f6ccf0 <GameCore::Definition::UnitAbility::SetIsShowFloatTextWhenEarned(bool)@plt>
    0x221c3c2: mov    rax,QWORD PTR [rbx]
    0x221c3c5: mov    esi,0x6
    0x221c3ca: mov    rdi,rbx
    0x221c3cd: call   QWORD PTR [rax+0xe8]
    0x221c3d3: mov    rdi,r14
    0x221c3d6: mov    rsi,rax
    0x221c3d9: call   1e16140 <GameCore::Definition::UnitAbility::SetUnitAbilityType(char const*)@plt>
    0x221c3de: mov    rax,r14
    0x221c3e1: add    rsp,0x8
    0x221c3e5: pop    rbx
    0x221c3e6: pop    r14
    0x221c3e8: ret
    0x221c3e9: mov    rbx,rax
    0x221c3ec: mov    rdi,r14
    0x221c3ef: call   1e79f60 <operator delete(void*)@plt>
    0x221c3f4: mov    rdi,rbx
    0x221c3f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221c2a0);
}

// XP2 pending 0x221c400
const char * UnitAbilityCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c400: lea    rax,[rip+0xc26803]        # 2e42c0a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcfea>
    0x221c407: ret
    */
    xp2::unimplemented(0x221c400);
}

// XP2 pending 0x221c410
const char * UnitAbilityCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c410: lea    rax,[rip+0xc26816]        # 2e42c2d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd00d>
    0x221c417: ret
    */
    xp2::unimplemented(0x221c410);
}

} // namespace xp2::GameCore::Definition
