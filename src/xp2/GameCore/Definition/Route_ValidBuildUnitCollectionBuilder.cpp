#include "xp2/GameCore/Definition/Route_ValidBuildUnitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216c40
GameCore::Definition::Route_ValidBuildUnit * Route_ValidBuildUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216c40: push   r14
    0x2216c42: push   rbx
    0x2216c43: push   rax
    0x2216c44: mov    r14,rdi
    0x2216c47: mov    edi,0x38
    0x2216c4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216c51: mov    rbx,rax
    0x2216c54: xorps  xmm0,xmm0
    0x2216c57: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2216c5b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2216c5f: movaps XMMWORD PTR [rbx],xmm0
    0x2216c62: mov    QWORD PTR [rbx+0x30],0x0
    0x2216c6a: mov    rdi,rbx
    0x2216c6d: call   1f75b30 <GameCore::Definition::Route_ValidBuildUnit::Route_ValidBuildUnit()@plt>
    0x2216c72: mov    rax,QWORD PTR [r14]
    0x2216c75: xor    esi,esi
    0x2216c77: mov    rdi,r14
    0x2216c7a: call   QWORD PTR [rax+0xf8]
    0x2216c80: mov    rdi,rbx
    0x2216c83: mov    esi,eax
    0x2216c85: call   1e3ad50 <GameCore::Definition::Route_ValidBuildUnit::SetDatabaseRowId(int)@plt>
    0x2216c8a: mov    rax,QWORD PTR [r14]
    0x2216c8d: mov    esi,0x1
    0x2216c92: mov    rdi,r14
    0x2216c95: call   QWORD PTR [rax+0xe8]
    0x2216c9b: mov    rdi,rbx
    0x2216c9e: mov    rsi,rax
    0x2216ca1: call   1e9ac20 <GameCore::Definition::Route_ValidBuildUnit::SetRouteType(char const*)@plt>
    0x2216ca6: mov    rax,QWORD PTR [r14]
    0x2216ca9: mov    esi,0x2
    0x2216cae: mov    rdi,r14
    0x2216cb1: call   QWORD PTR [rax+0xe8]
    0x2216cb7: mov    rdi,rbx
    0x2216cba: mov    rsi,rax
    0x2216cbd: call   1e9abd0 <GameCore::Definition::Route_ValidBuildUnit::SetUnitType(char const*)@plt>
    0x2216cc2: mov    rax,rbx
    0x2216cc5: add    rsp,0x8
    0x2216cc9: pop    rbx
    0x2216cca: pop    r14
    0x2216ccc: ret
    0x2216ccd: mov    r14,rax
    0x2216cd0: mov    rdi,rbx
    0x2216cd3: call   1e79f60 <operator delete(void*)@plt>
    0x2216cd8: mov    rdi,r14
    0x2216cdb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2216c40);
}

// XP2 pending 0x2216ce0
const char * Route_ValidBuildUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216ce0: lea    rax,[rip+0xc2a3d2]        # 2e410b9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb499>
    0x2216ce7: ret
    */
    xp2::unimplemented(0x2216ce0);
}

// XP2 pending 0x2216cf0
const char * Route_ValidBuildUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216cf0: lea    rax,[rip+0xc2a3ed]        # 2e410e4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb4c4>
    0x2216cf7: ret
    */
    xp2::unimplemented(0x2216cf0);
}

} // namespace xp2::GameCore::Definition
