#include "xp2/GameCore/Definition/BarbarianTribe_ExtraUnitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ea6b0
GameCore::Definition::BarbarianTribe_ExtraUnit * BarbarianTribe_ExtraUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ea6b0: push   r14
    0x21ea6b2: push   rbx
    0x21ea6b3: push   rax
    0x21ea6b4: mov    r14,rdi
    0x21ea6b7: mov    edi,0x38
    0x21ea6bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21ea6c1: mov    rbx,rax
    0x21ea6c4: xorps  xmm0,xmm0
    0x21ea6c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ea6cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ea6cf: movaps XMMWORD PTR [rbx],xmm0
    0x21ea6d2: mov    QWORD PTR [rbx+0x30],0x0
    0x21ea6da: mov    rdi,rbx
    0x21ea6dd: call   1e40a40 <GameCore::Definition::BarbarianTribe_ExtraUnit::BarbarianTribe_ExtraUnit()@plt>
    0x21ea6e2: mov    rax,QWORD PTR [r14]
    0x21ea6e5: xor    esi,esi
    0x21ea6e7: mov    rdi,r14
    0x21ea6ea: call   QWORD PTR [rax+0xf8]
    0x21ea6f0: mov    rdi,rbx
    0x21ea6f3: mov    esi,eax
    0x21ea6f5: call   1e23d50 <GameCore::Definition::BarbarianTribe_ExtraUnit::SetDatabaseRowId(int)@plt>
    0x21ea6fa: mov    rax,QWORD PTR [r14]
    0x21ea6fd: mov    esi,0x1
    0x21ea702: mov    rdi,r14
    0x21ea705: call   QWORD PTR [rax+0xf8]
    0x21ea70b: mov    rdi,rbx
    0x21ea70e: mov    esi,eax
    0x21ea710: call   1e8ea00 <GameCore::Definition::BarbarianTribe_ExtraUnit::SetNumber(int)@plt>
    0x21ea715: mov    rax,QWORD PTR [r14]
    0x21ea718: mov    esi,0x2
    0x21ea71d: mov    rdi,r14
    0x21ea720: call   QWORD PTR [rax+0xe8]
    0x21ea726: mov    rdi,rbx
    0x21ea729: mov    rsi,rax
    0x21ea72c: call   1e12fa0 <GameCore::Definition::BarbarianTribe_ExtraUnit::SetTribeType(char const*)@plt>
    0x21ea731: mov    rax,QWORD PTR [r14]
    0x21ea734: mov    esi,0x3
    0x21ea739: mov    rdi,r14
    0x21ea73c: call   QWORD PTR [rax+0xe8]
    0x21ea742: mov    rdi,rbx
    0x21ea745: mov    rsi,rax
    0x21ea748: call   1e4c2e0 <GameCore::Definition::BarbarianTribe_ExtraUnit::SetUnitType(char const*)@plt>
    0x21ea74d: mov    rax,rbx
    0x21ea750: add    rsp,0x8
    0x21ea754: pop    rbx
    0x21ea755: pop    r14
    0x21ea757: ret
    0x21ea758: mov    r14,rax
    0x21ea75b: mov    rdi,rbx
    0x21ea75e: call   1e79f60 <operator delete(void*)@plt>
    0x21ea763: mov    rdi,r14
    0x21ea766: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ea6b0);
}

// XP2 pending 0x21ea770
const char * BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ea770: lea    rax,[rip+0xc4c20a]        # 2e36981 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd61>
    0x21ea777: ret
    */
    xp2::unimplemented(0x21ea770);
}

// XP2 pending 0x21ea780
const char * BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ea780: lea    rax,[rip+0xc4c229]        # 2e369b0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd90>
    0x21ea787: ret
    */
    xp2::unimplemented(0x21ea780);
}

} // namespace xp2::GameCore::Definition
