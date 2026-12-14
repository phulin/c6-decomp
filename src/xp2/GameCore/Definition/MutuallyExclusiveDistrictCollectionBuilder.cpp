#include "xp2/GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203660
GameCore::Definition::MutuallyExclusiveDistrict * MutuallyExclusiveDistrictCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203660: push   r14
    0x2203662: push   rbx
    0x2203663: push   rax
    0x2203664: mov    r14,rdi
    0x2203667: mov    edi,0x38
    0x220366c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203671: mov    rbx,rax
    0x2203674: xorps  xmm0,xmm0
    0x2203677: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220367b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220367f: movaps XMMWORD PTR [rbx],xmm0
    0x2203682: mov    QWORD PTR [rbx+0x30],0x0
    0x220368a: mov    rdi,rbx
    0x220368d: call   1f8bf60 <GameCore::Definition::MutuallyExclusiveDistrict::MutuallyExclusiveDistrict()@plt>
    0x2203692: mov    rax,QWORD PTR [r14]
    0x2203695: xor    esi,esi
    0x2203697: mov    rdi,r14
    0x220369a: call   QWORD PTR [rax+0xf8]
    0x22036a0: mov    rdi,rbx
    0x22036a3: mov    esi,eax
    0x22036a5: call   1e93840 <GameCore::Definition::MutuallyExclusiveDistrict::SetDatabaseRowId(int)@plt>
    0x22036aa: mov    rax,QWORD PTR [r14]
    0x22036ad: mov    esi,0x1
    0x22036b2: mov    rdi,r14
    0x22036b5: call   QWORD PTR [rax+0xe8]
    0x22036bb: mov    rdi,rbx
    0x22036be: mov    rsi,rax
    0x22036c1: call   1f456b0 <GameCore::Definition::MutuallyExclusiveDistrict::SetDistrict(char const*)@plt>
    0x22036c6: mov    rax,QWORD PTR [r14]
    0x22036c9: mov    esi,0x2
    0x22036ce: mov    rdi,r14
    0x22036d1: call   QWORD PTR [rax+0xe8]
    0x22036d7: mov    rdi,rbx
    0x22036da: mov    rsi,rax
    0x22036dd: call   1f65e90 <GameCore::Definition::MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrict(char const*)@plt>
    0x22036e2: mov    rax,rbx
    0x22036e5: add    rsp,0x8
    0x22036e9: pop    rbx
    0x22036ea: pop    r14
    0x22036ec: ret
    0x22036ed: mov    r14,rax
    0x22036f0: mov    rdi,rbx
    0x22036f3: call   1e79f60 <operator delete(void*)@plt>
    0x22036f8: mov    rdi,r14
    0x22036fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203660);
}

// XP2 pending 0x2203700
const char * MutuallyExclusiveDistrictCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203700: lea    rax,[rip+0xc3ad3a]        # 2e3e441 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8821>
    0x2203707: ret
    */
    xp2::unimplemented(0x2203700);
}

// XP2 pending 0x2203710
const char * MutuallyExclusiveDistrictCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203710: lea    rax,[rip+0xc3ad5a]        # 2e3e471 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8851>
    0x2203717: ret
    */
    xp2::unimplemented(0x2203710);
}

} // namespace xp2::GameCore::Definition
