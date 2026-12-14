#include "xp2/GameCore/Definition/StartBiasFeatureCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217c60
GameCore::Definition::StartBiasFeature * StartBiasFeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217c60: push   r14
    0x2217c62: push   rbx
    0x2217c63: push   rax
    0x2217c64: mov    r14,rdi
    0x2217c67: mov    edi,0x40
    0x2217c6c: call   1e72570 <operator new(unsigned long)@plt>
    0x2217c71: mov    rbx,rax
    0x2217c74: xorps  xmm0,xmm0
    0x2217c77: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2217c7b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2217c7f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2217c83: movaps XMMWORD PTR [rbx],xmm0
    0x2217c86: mov    rdi,rbx
    0x2217c89: call   1f3e400 <GameCore::Definition::StartBiasFeature::StartBiasFeature()@plt>
    0x2217c8e: mov    rax,QWORD PTR [r14]
    0x2217c91: xor    esi,esi
    0x2217c93: mov    rdi,r14
    0x2217c96: call   QWORD PTR [rax+0xf8]
    0x2217c9c: mov    rdi,rbx
    0x2217c9f: mov    esi,eax
    0x2217ca1: call   1f10e10 <GameCore::Definition::StartBiasFeature::SetDatabaseRowId(int)@plt>
    0x2217ca6: mov    rax,QWORD PTR [r14]
    0x2217ca9: mov    esi,0x1
    0x2217cae: mov    rdi,r14
    0x2217cb1: call   QWORD PTR [rax+0xe8]
    0x2217cb7: mov    rdi,rbx
    0x2217cba: mov    rsi,rax
    0x2217cbd: call   1e68b10 <GameCore::Definition::StartBiasFeature::SetCivilizationType(char const*)@plt>
    0x2217cc2: mov    rax,QWORD PTR [r14]
    0x2217cc5: mov    esi,0x2
    0x2217cca: mov    rdi,r14
    0x2217ccd: call   QWORD PTR [rax+0xe8]
    0x2217cd3: mov    rdi,rbx
    0x2217cd6: mov    rsi,rax
    0x2217cd9: call   1e35df0 <GameCore::Definition::StartBiasFeature::SetFeatureType(char const*)@plt>
    0x2217cde: mov    rax,QWORD PTR [r14]
    0x2217ce1: mov    esi,0x3
    0x2217ce6: mov    rdi,r14
    0x2217ce9: call   QWORD PTR [rax+0xf8]
    0x2217cef: mov    rdi,rbx
    0x2217cf2: mov    esi,eax
    0x2217cf4: call   1fb5890 <GameCore::Definition::StartBiasFeature::SetTier(int)@plt>
    0x2217cf9: mov    rax,rbx
    0x2217cfc: add    rsp,0x8
    0x2217d00: pop    rbx
    0x2217d01: pop    r14
    0x2217d03: ret
    0x2217d04: mov    r14,rax
    0x2217d07: mov    rdi,rbx
    0x2217d0a: call   1e79f60 <operator delete(void*)@plt>
    0x2217d0f: mov    rdi,r14
    0x2217d12: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2217c60);
}

// XP2 pending 0x2217d20
const char * StartBiasFeatureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217d20: lea    rax,[rip+0xc29973]        # 2e4169a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xba7a>
    0x2217d27: ret
    */
    xp2::unimplemented(0x2217d20);
}

// XP2 pending 0x2217d30
const char * StartBiasFeatureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217d30: lea    rax,[rip+0xc2998a]        # 2e416c1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbaa1>
    0x2217d37: ret
    */
    xp2::unimplemented(0x2217d30);
}

} // namespace xp2::GameCore::Definition
