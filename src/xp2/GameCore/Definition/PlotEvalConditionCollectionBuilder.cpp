#include "xp2/GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22051b0
GameCore::Definition::PlotEvalCondition * PlotEvalConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22051b0: push   r14
    0x22051b2: push   rbx
    0x22051b3: push   rax
    0x22051b4: mov    rbx,rdi
    0x22051b7: mov    edi,0x50
    0x22051bc: call   1e72570 <operator new(unsigned long)@plt>
    0x22051c1: mov    r14,rax
    0x22051c4: xorps  xmm0,xmm0
    0x22051c7: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22051cc: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22051d1: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22051d6: movaps XMMWORD PTR [r14+0x10],xmm0
    0x22051db: movaps XMMWORD PTR [r14],xmm0
    0x22051df: mov    rdi,r14
    0x22051e2: call   1e26e40 <GameCore::Definition::PlotEvalCondition::PlotEvalCondition()@plt>
    0x22051e7: mov    rax,QWORD PTR [rbx]
    0x22051ea: xor    esi,esi
    0x22051ec: mov    rdi,rbx
    0x22051ef: call   QWORD PTR [rax+0xf8]
    0x22051f5: mov    rdi,r14
    0x22051f8: mov    esi,eax
    0x22051fa: call   1eed2b0 <GameCore::Definition::PlotEvalCondition::SetDatabaseRowId(int)@plt>
    0x22051ff: mov    rax,QWORD PTR [rbx]
    0x2205202: mov    esi,0x1
    0x2205207: mov    rdi,rbx
    0x220520a: call   QWORD PTR [rax+0xe8]
    0x2205210: mov    rdi,r14
    0x2205213: mov    rsi,rax
    0x2205216: call   1fb1b30 <GameCore::Definition::PlotEvalCondition::SetConditionType(char const*)@plt>
    0x220521b: mov    rax,QWORD PTR [rbx]
    0x220521e: mov    esi,0x2
    0x2205223: mov    rdi,rbx
    0x2205226: call   QWORD PTR [rax+0xd0]
    0x220522c: cmp    eax,0x5
    0x220522f: jne    2205238
    0x2205231: xor    esi,esi
    0x2205233: mov    rdi,r14
    0x2205236: jmp    220524f
    0x2205238: mov    rax,QWORD PTR [rbx]
    0x220523b: mov    esi,0x2
    0x2205240: mov    rdi,rbx
    0x2205243: call   QWORD PTR [rax+0xe8]
    0x2205249: mov    rdi,r14
    0x220524c: mov    rsi,rax
    0x220524f: call   1e69de0 <GameCore::Definition::PlotEvalCondition::SetGoodTooltipString(char const*)@plt>
    0x2205254: mov    rax,QWORD PTR [rbx]
    0x2205257: mov    esi,0x3
    0x220525c: mov    rdi,rbx
    0x220525f: call   QWORD PTR [rax+0xf8]
    0x2205265: mov    rdi,r14
    0x2205268: mov    esi,eax
    0x220526a: call   1f318a0 <GameCore::Definition::PlotEvalCondition::SetGoodValue(int)@plt>
    0x220526f: mov    rax,QWORD PTR [rbx]
    0x2205272: mov    esi,0x4
    0x2205277: mov    rdi,rbx
    0x220527a: call   QWORD PTR [rax+0xd0]
    0x2205280: cmp    eax,0x5
    0x2205283: jne    220528c
    0x2205285: xor    esi,esi
    0x2205287: mov    rdi,r14
    0x220528a: jmp    22052a3
    0x220528c: mov    rax,QWORD PTR [rbx]
    0x220528f: mov    esi,0x4
    0x2205294: mov    rdi,rbx
    0x2205297: call   QWORD PTR [rax+0xe8]
    0x220529d: mov    rdi,r14
    0x22052a0: mov    rsi,rax
    0x22052a3: call   1f7fb40 <GameCore::Definition::PlotEvalCondition::SetPoorTooltipString(char const*)@plt>
    0x22052a8: mov    rax,QWORD PTR [rbx]
    0x22052ab: mov    esi,0x5
    0x22052b0: mov    rdi,rbx
    0x22052b3: call   QWORD PTR [rax+0xf8]
    0x22052b9: mov    rdi,r14
    0x22052bc: mov    esi,eax
    0x22052be: call   1f9d9f0 <GameCore::Definition::PlotEvalCondition::SetPoorValue(int)@plt>
    0x22052c3: mov    rax,QWORD PTR [rbx]
    0x22052c6: mov    esi,0x6
    0x22052cb: mov    rdi,rbx
    0x22052ce: call   QWORD PTR [rax+0xf8]
    0x22052d4: mov    rdi,r14
    0x22052d7: mov    esi,eax
    0x22052d9: call   1f1fc90 <GameCore::Definition::PlotEvalCondition::SetValue(int)@plt>
    0x22052de: mov    rax,r14
    0x22052e1: add    rsp,0x8
    0x22052e5: pop    rbx
    0x22052e6: pop    r14
    0x22052e8: ret
    0x22052e9: mov    rbx,rax
    0x22052ec: mov    rdi,r14
    0x22052ef: call   1e79f60 <operator delete(void*)@plt>
    0x22052f4: mov    rdi,rbx
    0x22052f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22051b0);
}

// XP2 pending 0x2205300
const char * PlotEvalConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2205300: lea    rax,[rip+0xc39a6b]        # 2e3ed72 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9152>
    0x2205307: ret
    */
    xp2::unimplemented(0x2205300);
}

// XP2 pending 0x2205310
const char * PlotEvalConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2205310: lea    rax,[rip+0xc39a83]        # 2e3ed9a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x917a>
    0x2205317: ret
    */
    xp2::unimplemented(0x2205310);
}

} // namespace xp2::GameCore::Definition
