#include "xp2/GameCore/Definition/ExcludedGreatPersonClassCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f8550
GameCore::Definition::ExcludedGreatPersonClass * ExcludedGreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8550: push   r14
    0x21f8552: push   rbx
    0x21f8553: push   rax
    0x21f8554: mov    r14,rdi
    0x21f8557: mov    edi,0x30
    0x21f855c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8561: mov    rbx,rax
    0x21f8564: xorps  xmm0,xmm0
    0x21f8567: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f856b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f856f: movaps XMMWORD PTR [rbx],xmm0
    0x21f8572: mov    rdi,rbx
    0x21f8575: call   1ecf970 <GameCore::Definition::ExcludedGreatPersonClass::ExcludedGreatPersonClass()@plt>
    0x21f857a: mov    rax,QWORD PTR [r14]
    0x21f857d: xor    esi,esi
    0x21f857f: mov    rdi,r14
    0x21f8582: call   QWORD PTR [rax+0xf8]
    0x21f8588: mov    rdi,rbx
    0x21f858b: mov    esi,eax
    0x21f858d: call   1efb7a0 <GameCore::Definition::ExcludedGreatPersonClass::SetDatabaseRowId(int)@plt>
    0x21f8592: mov    rax,QWORD PTR [r14]
    0x21f8595: mov    esi,0x1
    0x21f859a: mov    rdi,r14
    0x21f859d: call   QWORD PTR [rax+0xe8]
    0x21f85a3: mov    rdi,rbx
    0x21f85a6: mov    rsi,rax
    0x21f85a9: call   1fa8640 <GameCore::Definition::ExcludedGreatPersonClass::SetGreatPersonClassType(char const*)@plt>
    0x21f85ae: mov    rax,QWORD PTR [r14]
    0x21f85b1: mov    esi,0x2
    0x21f85b6: mov    rdi,r14
    0x21f85b9: call   QWORD PTR [rax+0xe8]
    0x21f85bf: mov    rdi,rbx
    0x21f85c2: mov    rsi,rax
    0x21f85c5: call   1f7b860 <GameCore::Definition::ExcludedGreatPersonClass::SetTraitType(char const*)@plt>
    0x21f85ca: mov    rax,rbx
    0x21f85cd: add    rsp,0x8
    0x21f85d1: pop    rbx
    0x21f85d2: pop    r14
    0x21f85d4: ret
    0x21f85d5: mov    r14,rax
    0x21f85d8: mov    rdi,rbx
    0x21f85db: call   1e79f60 <operator delete(void*)@plt>
    0x21f85e0: mov    rdi,r14
    0x21f85e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8550);
}

// XP2 pending 0x21f85f0
const char * ExcludedGreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f85f0: lea    rax,[rip+0xc42441]        # 2e3aa38 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4e18>
    0x21f85f7: ret
    */
    xp2::unimplemented(0x21f85f0);
}

// XP2 pending 0x21f8600
const char * ExcludedGreatPersonClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f8600: lea    rax,[rip+0xc42461]        # 2e3aa68 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4e48>
    0x21f8607: ret
    */
    xp2::unimplemented(0x21f8600);
}

} // namespace xp2::GameCore::Definition
