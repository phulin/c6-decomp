#include "xp2/GameCore/Definition/Visibility_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221f130
GameCore::Definition::Visibility_XP2 * Visibility_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f130: push   r14
    0x221f132: push   rbx
    0x221f133: push   rax
    0x221f134: mov    r14,rdi
    0x221f137: mov    edi,0x30
    0x221f13c: call   1e72570 <operator new(unsigned long)@plt>
    0x221f141: mov    rbx,rax
    0x221f144: xorps  xmm0,xmm0
    0x221f147: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f14b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f14f: movaps XMMWORD PTR [rbx],xmm0
    0x221f152: mov    rdi,rbx
    0x221f155: call   1efc880 <GameCore::Definition::Visibility_XP2::Visibility_XP2()@plt>
    0x221f15a: mov    rax,QWORD PTR [r14]
    0x221f15d: xor    esi,esi
    0x221f15f: mov    rdi,r14
    0x221f162: call   QWORD PTR [rax+0xf8]
    0x221f168: mov    rdi,rbx
    0x221f16b: mov    esi,eax
    0x221f16d: call   1ecc1a0 <GameCore::Definition::Visibility_XP2::SetDatabaseRowId(int)@plt>
    0x221f172: mov    rax,QWORD PTR [r14]
    0x221f175: mov    esi,0x1
    0x221f17a: mov    rdi,r14
    0x221f17d: call   QWORD PTR [rax+0xf0]
    0x221f183: movzx  esi,al
    0x221f186: mov    rdi,rbx
    0x221f189: call   1e6c4e0 <GameCore::Definition::Visibility_XP2::SetIsEspionageViewAll(bool)@plt>
    0x221f18e: mov    rax,QWORD PTR [r14]
    0x221f191: mov    esi,0x2
    0x221f196: mov    rdi,r14
    0x221f199: call   QWORD PTR [rax+0xf0]
    0x221f19f: movzx  esi,al
    0x221f1a2: mov    rdi,rbx
    0x221f1a5: call   1fb7380 <GameCore::Definition::Visibility_XP2::SetIsEspionageViewCapital(bool)@plt>
    0x221f1aa: mov    rax,QWORD PTR [r14]
    0x221f1ad: mov    esi,0x3
    0x221f1b2: mov    rdi,r14
    0x221f1b5: call   QWORD PTR [rax+0xe8]
    0x221f1bb: mov    rdi,rbx
    0x221f1be: mov    rsi,rax
    0x221f1c1: call   1ecaf90 <GameCore::Definition::Visibility_XP2::SetVisibilityType(char const*)@plt>
    0x221f1c6: mov    rax,rbx
    0x221f1c9: add    rsp,0x8
    0x221f1cd: pop    rbx
    0x221f1ce: pop    r14
    0x221f1d0: ret
    0x221f1d1: mov    r14,rax
    0x221f1d4: mov    rdi,rbx
    0x221f1d7: call   1e79f60 <operator delete(void*)@plt>
    0x221f1dc: mov    rdi,r14
    0x221f1df: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221f130);
}

// XP2 pending 0x221f1f0
const char * Visibility_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f1f0: lea    rax,[rip+0xc24706]        # 2e438fd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdcdd>
    0x221f1f7: ret
    */
    xp2::unimplemented(0x221f1f0);
}

// XP2 pending 0x221f200
const char * Visibility_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f200: lea    rax,[rip+0xc2471c]        # 2e43923 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdd03>
    0x221f207: ret
    */
    xp2::unimplemented(0x221f200);
}

} // namespace xp2::GameCore::Definition
