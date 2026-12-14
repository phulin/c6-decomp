#include "xp2/GameCore/Definition/Adjacent_AppealYieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e7df0
GameCore::Definition::Adjacent_AppealYieldChange * Adjacent_AppealYieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e7df0: push   r14
    0x21e7df2: push   rbx
    0x21e7df3: push   rax
    0x21e7df4: mov    rbx,rdi
    0x21e7df7: mov    edi,0x58
    0x21e7dfc: call   1e72570 <operator new(unsigned long)@plt>
    0x21e7e01: mov    r14,rax
    0x21e7e04: xorps  xmm0,xmm0
    0x21e7e07: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21e7e0c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21e7e11: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e7e16: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e7e1b: movaps XMMWORD PTR [r14],xmm0
    0x21e7e1f: mov    QWORD PTR [r14+0x50],0x0
    0x21e7e27: mov    rdi,r14
    0x21e7e2a: call   1ea13c0 <GameCore::Definition::Adjacent_AppealYieldChange::Adjacent_AppealYieldChange()@plt>
    0x21e7e2f: mov    rax,QWORD PTR [rbx]
    0x21e7e32: xor    esi,esi
    0x21e7e34: mov    rdi,rbx
    0x21e7e37: call   QWORD PTR [rax+0xf8]
    0x21e7e3d: mov    rdi,r14
    0x21e7e40: mov    esi,eax
    0x21e7e42: call   1e63d90 <GameCore::Definition::Adjacent_AppealYieldChange::SetDatabaseRowId(int)@plt>
    0x21e7e47: mov    rax,QWORD PTR [rbx]
    0x21e7e4a: mov    esi,0x1
    0x21e7e4f: mov    rdi,rbx
    0x21e7e52: call   QWORD PTR [rax+0xe8]
    0x21e7e58: mov    rdi,r14
    0x21e7e5b: mov    rsi,rax
    0x21e7e5e: call   1ea11c0 <GameCore::Definition::Adjacent_AppealYieldChange::SetBuildingType(char const*)@plt>
    0x21e7e63: mov    rax,QWORD PTR [rbx]
    0x21e7e66: mov    esi,0x2
    0x21e7e6b: mov    rdi,rbx
    0x21e7e6e: call   QWORD PTR [rax+0xe8]
    0x21e7e74: mov    rdi,r14
    0x21e7e77: mov    rsi,rax
    0x21e7e7a: call   1e4c3f0 <GameCore::Definition::Adjacent_AppealYieldChange::SetDescription(char const*)@plt>
    0x21e7e7f: mov    rax,QWORD PTR [rbx]
    0x21e7e82: mov    esi,0x3
    0x21e7e87: mov    rdi,rbx
    0x21e7e8a: call   QWORD PTR [rax+0xe8]
    0x21e7e90: mov    rdi,r14
    0x21e7e93: mov    rsi,rax
    0x21e7e96: call   1f91890 <GameCore::Definition::Adjacent_AppealYieldChange::SetDistrictType(char const*)@plt>
    0x21e7e9b: mov    rax,QWORD PTR [rbx]
    0x21e7e9e: mov    esi,0x4
    0x21e7ea3: mov    rdi,rbx
    0x21e7ea6: call   QWORD PTR [rax+0xf8]
    0x21e7eac: mov    rdi,r14
    0x21e7eaf: mov    esi,eax
    0x21e7eb1: call   1f083f0 <GameCore::Definition::Adjacent_AppealYieldChange::SetMaximumValue(int)@plt>
    0x21e7eb6: mov    rax,QWORD PTR [rbx]
    0x21e7eb9: mov    esi,0x5
    0x21e7ebe: mov    rdi,rbx
    0x21e7ec1: call   QWORD PTR [rax+0xf8]
    0x21e7ec7: mov    rdi,r14
    0x21e7eca: mov    esi,eax
    0x21e7ecc: call   1f5a960 <GameCore::Definition::Adjacent_AppealYieldChange::SetMinimumValue(int)@plt>
    0x21e7ed1: mov    rax,QWORD PTR [rbx]
    0x21e7ed4: mov    esi,0x6
    0x21e7ed9: mov    rdi,rbx
    0x21e7edc: call   QWORD PTR [rax+0xf0]
    0x21e7ee2: movzx  esi,al
    0x21e7ee5: mov    rdi,r14
    0x21e7ee8: call   1f58dd0 <GameCore::Definition::Adjacent_AppealYieldChange::SetIsUnimproved(bool)@plt>
    0x21e7eed: mov    rax,QWORD PTR [rbx]
    0x21e7ef0: mov    esi,0x7
    0x21e7ef5: mov    rdi,rbx
    0x21e7ef8: call   QWORD PTR [rax+0xf8]
    0x21e7efe: mov    rdi,r14
    0x21e7f01: mov    esi,eax
    0x21e7f03: call   1e18600 <GameCore::Definition::Adjacent_AppealYieldChange::SetYieldChange(int)@plt>
    0x21e7f08: mov    rax,QWORD PTR [rbx]
    0x21e7f0b: mov    esi,0x8
    0x21e7f10: mov    rdi,rbx
    0x21e7f13: call   QWORD PTR [rax+0xe8]
    0x21e7f19: mov    rdi,r14
    0x21e7f1c: mov    rsi,rax
    0x21e7f1f: call   1eceeb0 <GameCore::Definition::Adjacent_AppealYieldChange::SetYieldType(char const*)@plt>
    0x21e7f24: mov    rax,r14
    0x21e7f27: add    rsp,0x8
    0x21e7f2b: pop    rbx
    0x21e7f2c: pop    r14
    0x21e7f2e: ret
    0x21e7f2f: mov    rbx,rax
    0x21e7f32: mov    rdi,r14
    0x21e7f35: call   1e79f60 <operator delete(void*)@plt>
    0x21e7f3a: mov    rdi,rbx
    0x21e7f3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e7df0);
}

// XP2 pending 0x21e7f50
const char * Adjacent_AppealYieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e7f50: lea    rax,[rip+0xc4ded1]        # 2e35e28 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x208>
    0x21e7f57: ret
    */
    xp2::unimplemented(0x21e7f50);
}

// XP2 pending 0x21e7f60
const char * Adjacent_AppealYieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e7f60: lea    rax,[rip+0xc4def2]        # 2e35e59 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x239>
    0x21e7f67: ret
    */
    xp2::unimplemented(0x21e7f60);
}

} // namespace xp2::GameCore::Definition
