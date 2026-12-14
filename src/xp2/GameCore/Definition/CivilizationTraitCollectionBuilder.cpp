#include "xp2/GameCore/Definition/CivilizationTraitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f01b0
GameCore::Definition::CivilizationTrait * CivilizationTraitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f01b0: push   r14
    0x21f01b2: push   rbx
    0x21f01b3: push   rax
    0x21f01b4: mov    r14,rdi
    0x21f01b7: mov    edi,0x30
    0x21f01bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f01c1: mov    rbx,rax
    0x21f01c4: xorps  xmm0,xmm0
    0x21f01c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f01cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f01cf: movaps XMMWORD PTR [rbx],xmm0
    0x21f01d2: mov    rdi,rbx
    0x21f01d5: call   1e60f60 <GameCore::Definition::CivilizationTrait::CivilizationTrait()@plt>
    0x21f01da: mov    rax,QWORD PTR [r14]
    0x21f01dd: xor    esi,esi
    0x21f01df: mov    rdi,r14
    0x21f01e2: call   QWORD PTR [rax+0xf8]
    0x21f01e8: mov    rdi,rbx
    0x21f01eb: mov    esi,eax
    0x21f01ed: call   1e6e1b0 <GameCore::Definition::CivilizationTrait::SetDatabaseRowId(int)@plt>
    0x21f01f2: mov    rax,QWORD PTR [r14]
    0x21f01f5: mov    esi,0x1
    0x21f01fa: mov    rdi,r14
    0x21f01fd: call   QWORD PTR [rax+0xe8]
    0x21f0203: mov    rdi,rbx
    0x21f0206: mov    rsi,rax
    0x21f0209: call   1e93c60 <GameCore::Definition::CivilizationTrait::SetCivilizationType(char const*)@plt>
    0x21f020e: mov    rax,QWORD PTR [r14]
    0x21f0211: mov    esi,0x2
    0x21f0216: mov    rdi,r14
    0x21f0219: call   QWORD PTR [rax+0xe8]
    0x21f021f: mov    rdi,rbx
    0x21f0222: mov    rsi,rax
    0x21f0225: call   1f5a8b0 <GameCore::Definition::CivilizationTrait::SetTraitType(char const*)@plt>
    0x21f022a: mov    rax,rbx
    0x21f022d: add    rsp,0x8
    0x21f0231: pop    rbx
    0x21f0232: pop    r14
    0x21f0234: ret
    0x21f0235: mov    r14,rax
    0x21f0238: mov    rdi,rbx
    0x21f023b: call   1e79f60 <operator delete(void*)@plt>
    0x21f0240: mov    rdi,r14
    0x21f0243: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f01b0);
}

// XP2 pending 0x21f0250
const char * CivilizationTraitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0250: lea    rax,[rip+0xc4817c]        # 2e383d3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x27b3>
    0x21f0257: ret
    */
    xp2::unimplemented(0x21f0250);
}

// XP2 pending 0x21f0260
const char * CivilizationTraitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0260: lea    rax,[rip+0xc48194]        # 2e383fb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x27db>
    0x21f0267: ret
    */
    xp2::unimplemented(0x21f0260);
}

} // namespace xp2::GameCore::Definition
