#include "xp2/GameCore/Definition/DeforestationEffectCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f1fc0
GameCore::Definition::DeforestationEffect * DeforestationEffectCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f1fc0: push   r14
    0x21f1fc2: push   rbx
    0x21f1fc3: push   rax
    0x21f1fc4: mov    rbx,rdi
    0x21f1fc7: mov    edi,0x40
    0x21f1fcc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f1fd1: mov    r14,rax
    0x21f1fd4: xorps  xmm0,xmm0
    0x21f1fd7: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f1fdc: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f1fe1: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f1fe6: movaps XMMWORD PTR [r14],xmm0
    0x21f1fea: mov    rdi,r14
    0x21f1fed: call   1fafe90 <GameCore::Definition::DeforestationEffect::DeforestationEffect()@plt>
    0x21f1ff2: mov    rax,QWORD PTR [rbx]
    0x21f1ff5: xor    esi,esi
    0x21f1ff7: mov    rdi,rbx
    0x21f1ffa: call   QWORD PTR [rax+0xf8]
    0x21f2000: mov    rdi,r14
    0x21f2003: mov    esi,eax
    0x21f2005: call   1ef7ca0 <GameCore::Definition::DeforestationEffect::SetDatabaseRowId(int)@plt>
    0x21f200a: mov    rax,QWORD PTR [rbx]
    0x21f200d: mov    esi,0x1
    0x21f2012: mov    rdi,rbx
    0x21f2015: call   QWORD PTR [rax+0xf8]
    0x21f201b: mov    rdi,r14
    0x21f201e: mov    esi,eax
    0x21f2020: call   1e88fa0 <GameCore::Definition::DeforestationEffect::SetCO2PercentModifier(int)@plt>
    0x21f2025: mov    rax,QWORD PTR [rbx]
    0x21f2028: mov    esi,0x2
    0x21f202d: mov    rdi,rbx
    0x21f2030: call   QWORD PTR [rax+0xe8]
    0x21f2036: mov    rdi,r14
    0x21f2039: mov    rsi,rax
    0x21f203c: call   1f1d3e0 <GameCore::Definition::DeforestationEffect::SetDeforestationEffectType(char const*)@plt>
    0x21f2041: mov    rax,QWORD PTR [rbx]
    0x21f2044: mov    esi,0x3
    0x21f2049: mov    rdi,rbx
    0x21f204c: call   QWORD PTR [rax+0x118]
    0x21f2052: mov    rdi,r14
    0x21f2055: call   1e543a0 <GameCore::Definition::DeforestationEffect::SetMaxAverageDeforestation(float)@plt>
    0x21f205a: mov    rax,QWORD PTR [rbx]
    0x21f205d: mov    esi,0x4
    0x21f2062: mov    rdi,rbx
    0x21f2065: call   QWORD PTR [rax+0xd0]
    0x21f206b: cmp    eax,0x5
    0x21f206e: jne    21f2077
    0x21f2070: xor    esi,esi
    0x21f2072: mov    rdi,r14
    0x21f2075: jmp    21f208e
    0x21f2077: mov    rax,QWORD PTR [rbx]
    0x21f207a: mov    esi,0x4
    0x21f207f: mov    rdi,rbx
    0x21f2082: call   QWORD PTR [rax+0xe8]
    0x21f2088: mov    rdi,r14
    0x21f208b: mov    rsi,rax
    0x21f208e: call   1fa3830 <GameCore::Definition::DeforestationEffect::SetName(char const*)@plt>
    0x21f2093: mov    rax,r14
    0x21f2096: add    rsp,0x8
    0x21f209a: pop    rbx
    0x21f209b: pop    r14
    0x21f209d: ret
    0x21f209e: mov    rbx,rax
    0x21f20a1: mov    rdi,r14
    0x21f20a4: call   1e79f60 <operator delete(void*)@plt>
    0x21f20a9: mov    rdi,rbx
    0x21f20ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f1fc0);
}

// XP2 pending 0x21f20c0
const char * DeforestationEffectCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f20c0: lea    rax,[rip+0xc46a3c]        # 2e38b03 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2ee3>
    0x21f20c7: ret
    */
    xp2::unimplemented(0x21f20c0);
}

// XP2 pending 0x21f20d0
const char * DeforestationEffectCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f20d0: lea    rax,[rip+0xc46a56]        # 2e38b2d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2f0d>
    0x21f20d7: ret
    */
    xp2::unimplemented(0x21f20d0);
}

} // namespace xp2::GameCore::Definition
