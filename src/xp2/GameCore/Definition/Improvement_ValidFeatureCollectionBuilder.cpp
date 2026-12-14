#include "xp2/GameCore/Definition/Improvement_ValidFeatureCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22009d0
GameCore::Definition::Improvement_ValidFeature * Improvement_ValidFeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22009d0: push   r14
    0x22009d2: push   rbx
    0x22009d3: push   rax
    0x22009d4: mov    rbx,rdi
    0x22009d7: mov    edi,0x60
    0x22009dc: call   1e72570 <operator new(unsigned long)@plt>
    0x22009e1: mov    r14,rax
    0x22009e4: xorps  xmm0,xmm0
    0x22009e7: movaps XMMWORD PTR [r14+0x50],xmm0
    0x22009ec: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22009f1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22009f6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22009fb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2200a00: movaps XMMWORD PTR [r14],xmm0
    0x2200a04: mov    rdi,r14
    0x2200a07: call   1ea53d0 <GameCore::Definition::Improvement_ValidFeature::Improvement_ValidFeature()@plt>
    0x2200a0c: mov    rax,QWORD PTR [rbx]
    0x2200a0f: xor    esi,esi
    0x2200a11: mov    rdi,rbx
    0x2200a14: call   QWORD PTR [rax+0xf8]
    0x2200a1a: mov    rdi,r14
    0x2200a1d: mov    esi,eax
    0x2200a1f: call   1e04aa0 <GameCore::Definition::Improvement_ValidFeature::SetDatabaseRowId(int)@plt>
    0x2200a24: mov    rax,QWORD PTR [rbx]
    0x2200a27: mov    esi,0x1
    0x2200a2c: mov    rdi,rbx
    0x2200a2f: call   QWORD PTR [rax+0xe8]
    0x2200a35: mov    rdi,r14
    0x2200a38: mov    rsi,rax
    0x2200a3b: call   1e5a860 <GameCore::Definition::Improvement_ValidFeature::SetFeatureType(char const*)@plt>
    0x2200a40: mov    rax,QWORD PTR [rbx]
    0x2200a43: mov    esi,0x2
    0x2200a48: mov    rdi,rbx
    0x2200a4b: call   QWORD PTR [rax+0xe8]
    0x2200a51: mov    rdi,r14
    0x2200a54: mov    rsi,rax
    0x2200a57: call   1ee5570 <GameCore::Definition::Improvement_ValidFeature::SetImprovementType(char const*)@plt>
    0x2200a5c: mov    rax,QWORD PTR [rbx]
    0x2200a5f: mov    esi,0x3
    0x2200a64: mov    rdi,rbx
    0x2200a67: call   QWORD PTR [rax+0xd0]
    0x2200a6d: cmp    eax,0x5
    0x2200a70: jne    2200a79
    0x2200a72: xor    esi,esi
    0x2200a74: mov    rdi,r14
    0x2200a77: jmp    2200a90
    0x2200a79: mov    rax,QWORD PTR [rbx]
    0x2200a7c: mov    esi,0x3
    0x2200a81: mov    rdi,rbx
    0x2200a84: call   QWORD PTR [rax+0xe8]
    0x2200a8a: mov    rdi,r14
    0x2200a8d: mov    rsi,rax
    0x2200a90: call   1e35250 <GameCore::Definition::Improvement_ValidFeature::SetPrereqCivic(char const*)@plt>
    0x2200a95: mov    rax,QWORD PTR [rbx]
    0x2200a98: mov    esi,0x4
    0x2200a9d: mov    rdi,rbx
    0x2200aa0: call   QWORD PTR [rax+0xd0]
    0x2200aa6: cmp    eax,0x5
    0x2200aa9: jne    2200ab2
    0x2200aab: xor    esi,esi
    0x2200aad: mov    rdi,r14
    0x2200ab0: jmp    2200ac9
    0x2200ab2: mov    rax,QWORD PTR [rbx]
    0x2200ab5: mov    esi,0x4
    0x2200aba: mov    rdi,rbx
    0x2200abd: call   QWORD PTR [rax+0xe8]
    0x2200ac3: mov    rdi,r14
    0x2200ac6: mov    rsi,rax
    0x2200ac9: call   1eae260 <GameCore::Definition::Improvement_ValidFeature::SetPrereqTech(char const*)@plt>
    0x2200ace: mov    rax,r14
    0x2200ad1: add    rsp,0x8
    0x2200ad5: pop    rbx
    0x2200ad6: pop    r14
    0x2200ad8: ret
    0x2200ad9: mov    rbx,rax
    0x2200adc: mov    rdi,r14
    0x2200adf: call   1e79f60 <operator delete(void*)@plt>
    0x2200ae4: mov    rdi,rbx
    0x2200ae7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22009d0);
}

// XP2 pending 0x2200af0
const char * Improvement_ValidFeatureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200af0: lea    rax,[rip+0xc3ca95]        # 2e3d58c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x796c>
    0x2200af7: ret
    */
    xp2::unimplemented(0x2200af0);
}

// XP2 pending 0x2200b00
const char * Improvement_ValidFeatureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200b00: lea    rax,[rip+0xc3cab4]        # 2e3d5bb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x799b>
    0x2200b07: ret
    */
    xp2::unimplemented(0x2200b00);
}

} // namespace xp2::GameCore::Definition
