#include "xp2/GameCore/Definition/DeforestationLevelCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f2160
GameCore::Definition::DeforestationLevel * DeforestationLevelCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f2160: push   r14
    0x21f2162: push   rbx
    0x21f2163: push   rax
    0x21f2164: mov    rbx,rdi
    0x21f2167: mov    edi,0x40
    0x21f216c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f2171: mov    r14,rax
    0x21f2174: xorps  xmm0,xmm0
    0x21f2177: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f217c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f2181: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f2186: movaps XMMWORD PTR [r14],xmm0
    0x21f218a: mov    rdi,r14
    0x21f218d: call   1f6b880 <GameCore::Definition::DeforestationLevel::DeforestationLevel()@plt>
    0x21f2192: mov    rax,QWORD PTR [rbx]
    0x21f2195: xor    esi,esi
    0x21f2197: mov    rdi,rbx
    0x21f219a: call   QWORD PTR [rax+0xf8]
    0x21f21a0: mov    rdi,r14
    0x21f21a3: mov    esi,eax
    0x21f21a5: call   1e49320 <GameCore::Definition::DeforestationLevel::SetDatabaseRowId(int)@plt>
    0x21f21aa: mov    rax,QWORD PTR [rbx]
    0x21f21ad: mov    esi,0x1
    0x21f21b2: mov    rdi,rbx
    0x21f21b5: call   QWORD PTR [rax+0xf8]
    0x21f21bb: mov    rdi,r14
    0x21f21be: mov    esi,eax
    0x21f21c0: call   1ed6cb0 <GameCore::Definition::DeforestationLevel::SetDeforestationPointsPerTurn(int)@plt>
    0x21f21c5: mov    rax,QWORD PTR [rbx]
    0x21f21c8: mov    esi,0x2
    0x21f21cd: mov    rdi,rbx
    0x21f21d0: call   QWORD PTR [rax+0xe8]
    0x21f21d6: mov    rdi,r14
    0x21f21d9: mov    rsi,rax
    0x21f21dc: call   1f07d10 <GameCore::Definition::DeforestationLevel::SetDeforestationType(char const*)@plt>
    0x21f21e1: mov    rax,QWORD PTR [rbx]
    0x21f21e4: mov    esi,0x3
    0x21f21e9: mov    rdi,rbx
    0x21f21ec: call   QWORD PTR [rax+0xe8]
    0x21f21f2: mov    rdi,r14
    0x21f21f5: mov    rsi,rax
    0x21f21f8: call   1f2f4b0 <GameCore::Definition::DeforestationLevel::SetDescription(char const*)@plt>
    0x21f21fd: mov    rax,QWORD PTR [rbx]
    0x21f2200: mov    esi,0x4
    0x21f2205: mov    rdi,rbx
    0x21f2208: call   QWORD PTR [rax+0xf8]
    0x21f220e: mov    rdi,r14
    0x21f2211: mov    esi,eax
    0x21f2213: call   1e95090 <GameCore::Definition::DeforestationLevel::SetMaxDeforestationPercent(int)@plt>
    0x21f2218: mov    rax,QWORD PTR [rbx]
    0x21f221b: mov    esi,0x5
    0x21f2220: mov    rdi,rbx
    0x21f2223: call   QWORD PTR [rax+0xe8]
    0x21f2229: mov    rdi,r14
    0x21f222c: mov    rsi,rax
    0x21f222f: call   1e21c20 <GameCore::Definition::DeforestationLevel::SetName(char const*)@plt>
    0x21f2234: mov    rax,r14
    0x21f2237: add    rsp,0x8
    0x21f223b: pop    rbx
    0x21f223c: pop    r14
    0x21f223e: ret
    0x21f223f: mov    rbx,rax
    0x21f2242: mov    rdi,r14
    0x21f2245: call   1e79f60 <operator delete(void*)@plt>
    0x21f224a: mov    rdi,rbx
    0x21f224d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f2160);
}

// XP2 pending 0x21f2260
const char * DeforestationLevelCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f2260: lea    rax,[rip+0xc46948]        # 2e38baf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2f8f>
    0x21f2267: ret
    */
    xp2::unimplemented(0x21f2260);
}

// XP2 pending 0x21f2270
const char * DeforestationLevelCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f2270: lea    rax,[rip+0xc46961]        # 2e38bd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2fb8>
    0x21f2277: ret
    */
    xp2::unimplemented(0x21f2270);
}

} // namespace xp2::GameCore::Definition
