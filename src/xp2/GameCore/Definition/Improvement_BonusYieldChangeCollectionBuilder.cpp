#include "xp2/GameCore/Definition/Improvement_BonusYieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ffe70
GameCore::Definition::Improvement_BonusYieldChange * Improvement_BonusYieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ffe70: push   r14
    0x21ffe72: push   rbx
    0x21ffe73: push   rax
    0x21ffe74: mov    rbx,rdi
    0x21ffe77: mov    edi,0x70
    0x21ffe7c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ffe81: mov    r14,rax
    0x21ffe84: xorps  xmm0,xmm0
    0x21ffe87: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21ffe8c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21ffe91: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21ffe96: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21ffe9b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21ffea0: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21ffea5: movaps XMMWORD PTR [r14],xmm0
    0x21ffea9: mov    rdi,r14
    0x21ffeac: call   1e4a4c0 <GameCore::Definition::Improvement_BonusYieldChange::Improvement_BonusYieldChange()@plt>
    0x21ffeb1: mov    rax,QWORD PTR [rbx]
    0x21ffeb4: xor    esi,esi
    0x21ffeb6: mov    rdi,rbx
    0x21ffeb9: call   QWORD PTR [rax+0xf8]
    0x21ffebf: mov    rdi,r14
    0x21ffec2: mov    esi,eax
    0x21ffec4: call   1f8dca0 <GameCore::Definition::Improvement_BonusYieldChange::SetDatabaseRowId(int)@plt>
    0x21ffec9: mov    rax,QWORD PTR [rbx]
    0x21ffecc: mov    esi,0x1
    0x21ffed1: mov    rdi,rbx
    0x21ffed4: call   QWORD PTR [rax+0xf8]
    0x21ffeda: mov    rdi,r14
    0x21ffedd: mov    esi,eax
    0x21ffedf: call   1f3b6d0 <GameCore::Definition::Improvement_BonusYieldChange::SetBonusYieldChange(int)@plt>
    0x21ffee4: mov    rax,QWORD PTR [rbx]
    0x21ffee7: mov    esi,0x2
    0x21ffeec: mov    rdi,rbx
    0x21ffeef: call   QWORD PTR [rax+0xf8]
    0x21ffef5: mov    rdi,r14
    0x21ffef8: mov    esi,eax
    0x21ffefa: call   1e34fb0 <GameCore::Definition::Improvement_BonusYieldChange::SetId(int)@plt>
    0x21ffeff: mov    rax,QWORD PTR [rbx]
    0x21fff02: mov    esi,0x3
    0x21fff07: mov    rdi,rbx
    0x21fff0a: call   QWORD PTR [rax+0xe8]
    0x21fff10: mov    rdi,r14
    0x21fff13: mov    rsi,rax
    0x21fff16: call   1e0e2b0 <GameCore::Definition::Improvement_BonusYieldChange::SetImprovementType(char const*)@plt>
    0x21fff1b: mov    rax,QWORD PTR [rbx]
    0x21fff1e: mov    esi,0x4
    0x21fff23: mov    rdi,rbx
    0x21fff26: call   QWORD PTR [rax+0xd0]
    0x21fff2c: cmp    eax,0x5
    0x21fff2f: jne    21fff38
    0x21fff31: xor    esi,esi
    0x21fff33: mov    rdi,r14
    0x21fff36: jmp    21fff4f
    0x21fff38: mov    rax,QWORD PTR [rbx]
    0x21fff3b: mov    esi,0x4
    0x21fff40: mov    rdi,rbx
    0x21fff43: call   QWORD PTR [rax+0xe8]
    0x21fff49: mov    rdi,r14
    0x21fff4c: mov    rsi,rax
    0x21fff4f: call   1f0d660 <GameCore::Definition::Improvement_BonusYieldChange::SetPrereqCivic(char const*)@plt>
    0x21fff54: mov    rax,QWORD PTR [rbx]
    0x21fff57: mov    esi,0x5
    0x21fff5c: mov    rdi,rbx
    0x21fff5f: call   QWORD PTR [rax+0xd0]
    0x21fff65: cmp    eax,0x5
    0x21fff68: jne    21fff71
    0x21fff6a: xor    esi,esi
    0x21fff6c: mov    rdi,r14
    0x21fff6f: jmp    21fff88
    0x21fff71: mov    rax,QWORD PTR [rbx]
    0x21fff74: mov    esi,0x5
    0x21fff79: mov    rdi,rbx
    0x21fff7c: call   QWORD PTR [rax+0xe8]
    0x21fff82: mov    rdi,r14
    0x21fff85: mov    rsi,rax
    0x21fff88: call   1fa5b00 <GameCore::Definition::Improvement_BonusYieldChange::SetPrereqTech(char const*)@plt>
    0x21fff8d: mov    rax,QWORD PTR [rbx]
    0x21fff90: mov    esi,0x6
    0x21fff95: mov    rdi,rbx
    0x21fff98: call   QWORD PTR [rax+0xe8]
    0x21fff9e: mov    rdi,r14
    0x21fffa1: mov    rsi,rax
    0x21fffa4: call   1ee7980 <GameCore::Definition::Improvement_BonusYieldChange::SetYieldType(char const*)@plt>
    0x21fffa9: mov    rax,r14
    0x21fffac: add    rsp,0x8
    0x21fffb0: pop    rbx
    0x21fffb1: pop    r14
    0x21fffb3: ret
    0x21fffb4: mov    rbx,rax
    0x21fffb7: mov    rdi,r14
    0x21fffba: call   1e79f60 <operator delete(void*)@plt>
    0x21fffbf: mov    rdi,rbx
    0x21fffc2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ffe70);
}

// XP2 pending 0x21fffd0
const char * Improvement_BonusYieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fffd0: lea    rax,[rip+0xc3d157]        # 2e3d12e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x750e>
    0x21fffd7: ret
    */
    xp2::unimplemented(0x21fffd0);
}

// XP2 pending 0x21fffe0
const char * Improvement_BonusYieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fffe0: lea    rax,[rip+0xc3d17a]        # 2e3d161 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7541>
    0x21fffe7: ret
    */
    xp2::unimplemented(0x21fffe0);
}

} // namespace xp2::GameCore::Definition
