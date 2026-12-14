#include "xp2/GameCore/Definition/ExcludedDistrictCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f8440
GameCore::Definition::ExcludedDistrict * ExcludedDistrictCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8440: push   r14
    0x21f8442: push   rbx
    0x21f8443: push   rax
    0x21f8444: mov    r14,rdi
    0x21f8447: mov    edi,0x30
    0x21f844c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8451: mov    rbx,rax
    0x21f8454: xorps  xmm0,xmm0
    0x21f8457: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f845b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f845f: movaps XMMWORD PTR [rbx],xmm0
    0x21f8462: mov    rdi,rbx
    0x21f8465: call   1f793e0 <GameCore::Definition::ExcludedDistrict::ExcludedDistrict()@plt>
    0x21f846a: mov    rax,QWORD PTR [r14]
    0x21f846d: xor    esi,esi
    0x21f846f: mov    rdi,r14
    0x21f8472: call   QWORD PTR [rax+0xf8]
    0x21f8478: mov    rdi,rbx
    0x21f847b: mov    esi,eax
    0x21f847d: call   1e85700 <GameCore::Definition::ExcludedDistrict::SetDatabaseRowId(int)@plt>
    0x21f8482: mov    rax,QWORD PTR [r14]
    0x21f8485: mov    esi,0x1
    0x21f848a: mov    rdi,r14
    0x21f848d: call   QWORD PTR [rax+0xe8]
    0x21f8493: mov    rdi,rbx
    0x21f8496: mov    rsi,rax
    0x21f8499: call   1e96b30 <GameCore::Definition::ExcludedDistrict::SetDistrictType(char const*)@plt>
    0x21f849e: mov    rax,QWORD PTR [r14]
    0x21f84a1: mov    esi,0x2
    0x21f84a6: mov    rdi,r14
    0x21f84a9: call   QWORD PTR [rax+0xe8]
    0x21f84af: mov    rdi,rbx
    0x21f84b2: mov    rsi,rax
    0x21f84b5: call   1edc080 <GameCore::Definition::ExcludedDistrict::SetTraitType(char const*)@plt>
    0x21f84ba: mov    rax,rbx
    0x21f84bd: add    rsp,0x8
    0x21f84c1: pop    rbx
    0x21f84c2: pop    r14
    0x21f84c4: ret
    0x21f84c5: mov    r14,rax
    0x21f84c8: mov    rdi,rbx
    0x21f84cb: call   1e79f60 <operator delete(void*)@plt>
    0x21f84d0: mov    rdi,r14
    0x21f84d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8440);
}

// XP2 pending 0x21f84e0
const char * ExcludedDistrictCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f84e0: lea    rax,[rip+0xc424de]        # 2e3a9c5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4da5>
    0x21f84e7: ret
    */
    xp2::unimplemented(0x21f84e0);
}

// XP2 pending 0x21f84f0
const char * ExcludedDistrictCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f84f0: lea    rax,[rip+0xc424f5]        # 2e3a9ec <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4dcc>
    0x21f84f7: ret
    */
    xp2::unimplemented(0x21f84f0);
}

} // namespace xp2::GameCore::Definition
