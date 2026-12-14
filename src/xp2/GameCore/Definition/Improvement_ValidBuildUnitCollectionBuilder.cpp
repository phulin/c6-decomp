#include "xp2/GameCore/Definition/Improvement_ValidBuildUnitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22007c0
GameCore::Definition::Improvement_ValidBuildUnit * Improvement_ValidBuildUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22007c0: push   r14
    0x22007c2: push   rbx
    0x22007c3: push   rax
    0x22007c4: mov    r14,rdi
    0x22007c7: mov    edi,0x38
    0x22007cc: call   1e72570 <operator new(unsigned long)@plt>
    0x22007d1: mov    rbx,rax
    0x22007d4: xorps  xmm0,xmm0
    0x22007d7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22007db: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22007df: movaps XMMWORD PTR [rbx],xmm0
    0x22007e2: mov    QWORD PTR [rbx+0x30],0x0
    0x22007ea: mov    rdi,rbx
    0x22007ed: call   1ed9790 <GameCore::Definition::Improvement_ValidBuildUnit::Improvement_ValidBuildUnit()@plt>
    0x22007f2: mov    rax,QWORD PTR [r14]
    0x22007f5: xor    esi,esi
    0x22007f7: mov    rdi,r14
    0x22007fa: call   QWORD PTR [rax+0xf8]
    0x2200800: mov    rdi,rbx
    0x2200803: mov    esi,eax
    0x2200805: call   1e49c30 <GameCore::Definition::Improvement_ValidBuildUnit::SetDatabaseRowId(int)@plt>
    0x220080a: mov    rax,QWORD PTR [r14]
    0x220080d: mov    esi,0x1
    0x2200812: mov    rdi,r14
    0x2200815: call   QWORD PTR [rax+0xf0]
    0x220081b: movzx  esi,al
    0x220081e: mov    rdi,rbx
    0x2200821: call   1faccd0 <GameCore::Definition::Improvement_ValidBuildUnit::SetIsConsumesCharge(bool)@plt>
    0x2200826: mov    rax,QWORD PTR [r14]
    0x2200829: mov    esi,0x2
    0x220082e: mov    rdi,r14
    0x2200831: call   QWORD PTR [rax+0xe8]
    0x2200837: mov    rdi,rbx
    0x220083a: mov    rsi,rax
    0x220083d: call   1e6c370 <GameCore::Definition::Improvement_ValidBuildUnit::SetImprovementType(char const*)@plt>
    0x2200842: mov    rax,QWORD PTR [r14]
    0x2200845: mov    esi,0x3
    0x220084a: mov    rdi,r14
    0x220084d: call   QWORD PTR [rax+0xe8]
    0x2200853: mov    rdi,rbx
    0x2200856: mov    rsi,rax
    0x2200859: call   1fb2ce0 <GameCore::Definition::Improvement_ValidBuildUnit::SetUnitType(char const*)@plt>
    0x220085e: mov    rax,QWORD PTR [r14]
    0x2200861: mov    esi,0x4
    0x2200866: mov    rdi,r14
    0x2200869: call   QWORD PTR [rax+0xf0]
    0x220086f: movzx  esi,al
    0x2200872: mov    rdi,rbx
    0x2200875: call   1edb4d0 <GameCore::Definition::Improvement_ValidBuildUnit::SetIsValidRepairOnly(bool)@plt>
    0x220087a: mov    rax,rbx
    0x220087d: add    rsp,0x8
    0x2200881: pop    rbx
    0x2200882: pop    r14
    0x2200884: ret
    0x2200885: mov    r14,rax
    0x2200888: mov    rdi,rbx
    0x220088b: call   1e79f60 <operator delete(void*)@plt>
    0x2200890: mov    rdi,r14
    0x2200893: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22007c0);
}

// XP2 pending 0x22008a0
const char * Improvement_ValidBuildUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22008a0: lea    rax,[rip+0xc3cc3b]        # 2e3d4e2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x78c2>
    0x22008a7: ret
    */
    xp2::unimplemented(0x22008a0);
}

// XP2 pending 0x22008b0
const char * Improvement_ValidBuildUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22008b0: lea    rax,[rip+0xc3cc5c]        # 2e3d513 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x78f3>
    0x22008b7: ret
    */
    xp2::unimplemented(0x22008b0);
}

} // namespace xp2::GameCore::Definition
