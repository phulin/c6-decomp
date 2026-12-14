#include "xp2/GameCore/Definition/District_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5c20
GameCore::Definition::District_XP2 * District_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5c20: push   r14
    0x21f5c22: push   rbx
    0x21f5c23: push   rax
    0x21f5c24: mov    rbx,rdi
    0x21f5c27: mov    edi,0x30
    0x21f5c2c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5c31: mov    r14,rax
    0x21f5c34: xorps  xmm0,xmm0
    0x21f5c37: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f5c3c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f5c41: movaps XMMWORD PTR [r14],xmm0
    0x21f5c45: mov    rdi,r14
    0x21f5c48: call   1f70690 <GameCore::Definition::District_XP2::District_XP2()@plt>
    0x21f5c4d: mov    rax,QWORD PTR [rbx]
    0x21f5c50: xor    esi,esi
    0x21f5c52: mov    rdi,rbx
    0x21f5c55: call   QWORD PTR [rax+0xf8]
    0x21f5c5b: mov    rdi,r14
    0x21f5c5e: mov    esi,eax
    0x21f5c60: call   1f43610 <GameCore::Definition::District_XP2::SetDatabaseRowId(int)@plt>
    0x21f5c65: mov    rax,QWORD PTR [rbx]
    0x21f5c68: mov    esi,0x1
    0x21f5c6d: mov    rdi,rbx
    0x21f5c70: call   QWORD PTR [rax+0xf8]
    0x21f5c76: mov    rdi,r14
    0x21f5c79: mov    esi,eax
    0x21f5c7b: call   1efd2a0 <GameCore::Definition::District_XP2::SetAttackRange(int)@plt>
    0x21f5c80: mov    rax,QWORD PTR [rbx]
    0x21f5c83: mov    esi,0x2
    0x21f5c88: mov    rdi,rbx
    0x21f5c8b: call   QWORD PTR [rax+0xf0]
    0x21f5c91: movzx  esi,al
    0x21f5c94: mov    rdi,r14
    0x21f5c97: call   1f75030 <GameCore::Definition::District_XP2::SetIsCanal(bool)@plt>
    0x21f5c9c: mov    rax,QWORD PTR [rbx]
    0x21f5c9f: mov    esi,0x3
    0x21f5ca4: mov    rdi,rbx
    0x21f5ca7: call   QWORD PTR [rax+0xe8]
    0x21f5cad: mov    rdi,r14
    0x21f5cb0: mov    rsi,rax
    0x21f5cb3: call   1f6a990 <GameCore::Definition::District_XP2::SetDistrictType(char const*)@plt>
    0x21f5cb8: mov    rax,QWORD PTR [rbx]
    0x21f5cbb: mov    esi,0x4
    0x21f5cc0: mov    rdi,rbx
    0x21f5cc3: call   QWORD PTR [rax+0xf0]
    0x21f5cc9: movzx  esi,al
    0x21f5ccc: mov    rdi,r14
    0x21f5ccf: call   1f3ef80 <GameCore::Definition::District_XP2::SetIsOnePerRiver(bool)@plt>
    0x21f5cd4: mov    rax,QWORD PTR [rbx]
    0x21f5cd7: mov    esi,0x5
    0x21f5cdc: mov    rdi,rbx
    0x21f5cdf: call   QWORD PTR [rax+0xf0]
    0x21f5ce5: movzx  esi,al
    0x21f5ce8: mov    rdi,r14
    0x21f5ceb: call   1f22220 <GameCore::Definition::District_XP2::SetIsPreventsDrought(bool)@plt>
    0x21f5cf0: mov    rax,QWORD PTR [rbx]
    0x21f5cf3: mov    esi,0x6
    0x21f5cf8: mov    rdi,rbx
    0x21f5cfb: call   QWORD PTR [rax+0xf0]
    0x21f5d01: movzx  esi,al
    0x21f5d04: mov    rdi,r14
    0x21f5d07: call   1f11770 <GameCore::Definition::District_XP2::SetIsPreventsFloods(bool)@plt>
    0x21f5d0c: mov    rax,r14
    0x21f5d0f: add    rsp,0x8
    0x21f5d13: pop    rbx
    0x21f5d14: pop    r14
    0x21f5d16: ret
    0x21f5d17: mov    rbx,rax
    0x21f5d1a: mov    rdi,r14
    0x21f5d1d: call   1e79f60 <operator delete(void*)@plt>
    0x21f5d22: mov    rdi,rbx
    0x21f5d25: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f5c20);
}

// XP2 pending 0x21f5d30
const char * District_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5d30: lea    rax,[rip+0xc4427f]        # 2e39fb6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4396>
    0x21f5d37: ret
    */
    xp2::unimplemented(0x21f5d30);
}

// XP2 pending 0x21f5d40
const char * District_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5d40: lea    rax,[rip+0xc44292]        # 2e39fd9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x43b9>
    0x21f5d47: ret
    */
    xp2::unimplemented(0x21f5d40);
}

} // namespace xp2::GameCore::Definition
