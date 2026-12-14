#include "xp2/GameCore/Definition/RealismSettingCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2209f50
GameCore::Definition::RealismSetting * RealismSettingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209f50: push   r14
    0x2209f52: push   rbx
    0x2209f53: push   rax
    0x2209f54: mov    rbx,rdi
    0x2209f57: mov    edi,0x40
    0x2209f5c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209f61: mov    r14,rax
    0x2209f64: xorps  xmm0,xmm0
    0x2209f67: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2209f6c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2209f71: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2209f76: movaps XMMWORD PTR [r14],xmm0
    0x2209f7a: mov    rdi,r14
    0x2209f7d: call   1eb80c0 <GameCore::Definition::RealismSetting::RealismSetting()@plt>
    0x2209f82: mov    rax,QWORD PTR [rbx]
    0x2209f85: xor    esi,esi
    0x2209f87: mov    rdi,rbx
    0x2209f8a: call   QWORD PTR [rax+0xf8]
    0x2209f90: mov    rdi,r14
    0x2209f93: mov    esi,eax
    0x2209f95: call   1f72230 <GameCore::Definition::RealismSetting::SetDatabaseRowId(int)@plt>
    0x2209f9a: mov    rax,QWORD PTR [rbx]
    0x2209f9d: mov    esi,0x1
    0x2209fa2: mov    rdi,rbx
    0x2209fa5: call   QWORD PTR [rax+0xf8]
    0x2209fab: mov    rdi,r14
    0x2209fae: mov    esi,eax
    0x2209fb0: call   1e7b390 <GameCore::Definition::RealismSetting::SetClimateChangePoints(int)@plt>
    0x2209fb5: mov    rax,QWORD PTR [rbx]
    0x2209fb8: mov    esi,0x2
    0x2209fbd: mov    rdi,rbx
    0x2209fc0: call   QWORD PTR [rax+0xf0]
    0x2209fc6: movzx  esi,al
    0x2209fc9: mov    rdi,r14
    0x2209fcc: call   1e42170 <GameCore::Definition::RealismSetting::SetIsExtraRange(bool)@plt>
    0x2209fd1: mov    rax,QWORD PTR [rbx]
    0x2209fd4: mov    esi,0x3
    0x2209fd9: mov    rdi,rbx
    0x2209fdc: call   QWORD PTR [rax+0xe8]
    0x2209fe2: mov    rdi,r14
    0x2209fe5: mov    rsi,rax
    0x2209fe8: call   1f72240 <GameCore::Definition::RealismSetting::SetName(char const*)@plt>
    0x2209fed: mov    rax,QWORD PTR [rbx]
    0x2209ff0: mov    esi,0x4
    0x2209ff5: mov    rdi,rbx
    0x2209ff8: call   QWORD PTR [rax+0xf8]
    0x2209ffe: mov    rdi,r14
    0x220a001: mov    esi,eax
    0x220a003: call   1f789d0 <GameCore::Definition::RealismSetting::SetPercentVolcanoesActive(int)@plt>
    0x220a008: mov    rax,QWORD PTR [rbx]
    0x220a00b: mov    esi,0x5
    0x220a010: mov    rdi,rbx
    0x220a013: call   QWORD PTR [rax+0xe8]
    0x220a019: mov    rdi,r14
    0x220a01c: mov    rsi,rax
    0x220a01f: call   1fb6120 <GameCore::Definition::RealismSetting::SetRealismSettingType(char const*)@plt>
    0x220a024: mov    rax,r14
    0x220a027: add    rsp,0x8
    0x220a02b: pop    rbx
    0x220a02c: pop    r14
    0x220a02e: ret
    0x220a02f: mov    rbx,rax
    0x220a032: mov    rdi,r14
    0x220a035: call   1e79f60 <operator delete(void*)@plt>
    0x220a03a: mov    rdi,rbx
    0x220a03d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209f50);
}

// XP2 pending 0x220a050
const char * RealismSettingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x220a050: lea    rax,[rip+0xc364d6]        # 2e4052d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa90d>
    0x220a057: ret
    */
    xp2::unimplemented(0x220a050);
}

// XP2 pending 0x220a060
const char * RealismSettingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x220a060: lea    rax,[rip+0xc364eb]        # 2e40552 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa932>
    0x220a067: ret
    */
    xp2::unimplemented(0x220a060);
}

} // namespace xp2::GameCore::Definition
