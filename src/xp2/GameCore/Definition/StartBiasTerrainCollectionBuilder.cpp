#include "xp2/GameCore/Definition/StartBiasTerrainCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217fe0
GameCore::Definition::StartBiasTerrain * StartBiasTerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217fe0: push   r14
    0x2217fe2: push   rbx
    0x2217fe3: push   rax
    0x2217fe4: mov    r14,rdi
    0x2217fe7: mov    edi,0x40
    0x2217fec: call   1e72570 <operator new(unsigned long)@plt>
    0x2217ff1: mov    rbx,rax
    0x2217ff4: xorps  xmm0,xmm0
    0x2217ff7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2217ffb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2217fff: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2218003: movaps XMMWORD PTR [rbx],xmm0
    0x2218006: mov    rdi,rbx
    0x2218009: call   1f9d3a0 <GameCore::Definition::StartBiasTerrain::StartBiasTerrain()@plt>
    0x221800e: mov    rax,QWORD PTR [r14]
    0x2218011: xor    esi,esi
    0x2218013: mov    rdi,r14
    0x2218016: call   QWORD PTR [rax+0xf8]
    0x221801c: mov    rdi,rbx
    0x221801f: mov    esi,eax
    0x2218021: call   1ed2cb0 <GameCore::Definition::StartBiasTerrain::SetDatabaseRowId(int)@plt>
    0x2218026: mov    rax,QWORD PTR [r14]
    0x2218029: mov    esi,0x1
    0x221802e: mov    rdi,r14
    0x2218031: call   QWORD PTR [rax+0xe8]
    0x2218037: mov    rdi,rbx
    0x221803a: mov    rsi,rax
    0x221803d: call   1fa6a80 <GameCore::Definition::StartBiasTerrain::SetCivilizationType(char const*)@plt>
    0x2218042: mov    rax,QWORD PTR [r14]
    0x2218045: mov    esi,0x2
    0x221804a: mov    rdi,r14
    0x221804d: call   QWORD PTR [rax+0xe8]
    0x2218053: mov    rdi,rbx
    0x2218056: mov    rsi,rax
    0x2218059: call   1e13dd0 <GameCore::Definition::StartBiasTerrain::SetTerrainType(char const*)@plt>
    0x221805e: mov    rax,QWORD PTR [r14]
    0x2218061: mov    esi,0x3
    0x2218066: mov    rdi,r14
    0x2218069: call   QWORD PTR [rax+0xf8]
    0x221806f: mov    rdi,rbx
    0x2218072: mov    esi,eax
    0x2218074: call   1ef3900 <GameCore::Definition::StartBiasTerrain::SetTier(int)@plt>
    0x2218079: mov    rax,rbx
    0x221807c: add    rsp,0x8
    0x2218080: pop    rbx
    0x2218081: pop    r14
    0x2218083: ret
    0x2218084: mov    r14,rax
    0x2218087: mov    rdi,rbx
    0x221808a: call   1e79f60 <operator delete(void*)@plt>
    0x221808f: mov    rdi,r14
    0x2218092: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2217fe0);
}

// XP2 pending 0x22180a0
const char * StartBiasTerrainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22180a0: lea    rax,[rip+0xc29762]        # 2e41809 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbbe9>
    0x22180a7: ret
    */
    xp2::unimplemented(0x22180a0);
}

// XP2 pending 0x22180b0
const char * StartBiasTerrainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22180b0: lea    rax,[rip+0xc29779]        # 2e41830 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbc10>
    0x22180b7: ret
    */
    xp2::unimplemented(0x22180b0);
}

} // namespace xp2::GameCore::Definition
