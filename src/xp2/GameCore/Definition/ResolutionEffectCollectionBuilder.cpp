#include "xp2/GameCore/Definition/ResolutionEffectCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2215060
GameCore::Definition::ResolutionEffect * ResolutionEffectCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215060: push   r14
    0x2215062: push   rbx
    0x2215063: push   rax
    0x2215064: mov    rbx,rdi
    0x2215067: mov    edi,0x30
    0x221506c: call   1e72570 <operator new(unsigned long)@plt>
    0x2215071: mov    r14,rax
    0x2215074: xorps  xmm0,xmm0
    0x2215077: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221507c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2215081: movaps XMMWORD PTR [r14],xmm0
    0x2215085: mov    rdi,r14
    0x2215088: call   1f844a0 <GameCore::Definition::ResolutionEffect::ResolutionEffect()@plt>
    0x221508d: mov    rax,QWORD PTR [rbx]
    0x2215090: xor    esi,esi
    0x2215092: mov    rdi,rbx
    0x2215095: call   QWORD PTR [rax+0xf8]
    0x221509b: mov    rdi,r14
    0x221509e: mov    esi,eax
    0x22150a0: call   1f48f40 <GameCore::Definition::ResolutionEffect::SetDatabaseRowId(int)@plt>
    0x22150a5: mov    rax,QWORD PTR [rbx]
    0x22150a8: mov    esi,0x1
    0x22150ad: mov    rdi,rbx
    0x22150b0: call   QWORD PTR [rax+0xe8]
    0x22150b6: mov    rdi,r14
    0x22150b9: mov    rsi,rax
    0x22150bc: call   1fad270 <GameCore::Definition::ResolutionEffect::SetModifierId(char const*)@plt>
    0x22150c1: mov    rax,QWORD PTR [rbx]
    0x22150c4: mov    esi,0x2
    0x22150c9: mov    rdi,rbx
    0x22150cc: call   QWORD PTR [rax+0xf8]
    0x22150d2: mov    rdi,r14
    0x22150d5: mov    esi,eax
    0x22150d7: call   1f2ba70 <GameCore::Definition::ResolutionEffect::SetResolutionEffectId(int)@plt>
    0x22150dc: mov    rax,QWORD PTR [rbx]
    0x22150df: mov    esi,0x3
    0x22150e4: mov    rdi,rbx
    0x22150e7: call   QWORD PTR [rax+0xe8]
    0x22150ed: mov    rdi,r14
    0x22150f0: mov    rsi,rax
    0x22150f3: call   1e26700 <GameCore::Definition::ResolutionEffect::SetResolutionType(char const*)@plt>
    0x22150f8: mov    rax,QWORD PTR [rbx]
    0x22150fb: mov    esi,0x4
    0x2215100: mov    rdi,rbx
    0x2215103: call   QWORD PTR [rax+0xf8]
    0x2215109: mov    rdi,r14
    0x221510c: mov    esi,eax
    0x221510e: call   1e35980 <GameCore::Definition::ResolutionEffect::SetWhichEffect(int)@plt>
    0x2215113: mov    rax,r14
    0x2215116: add    rsp,0x8
    0x221511a: pop    rbx
    0x221511b: pop    r14
    0x221511d: ret
    0x221511e: mov    rbx,rax
    0x2215121: mov    rdi,r14
    0x2215124: call   1e79f60 <operator delete(void*)@plt>
    0x2215129: mov    rdi,rbx
    0x221512c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2215060);
}

// XP2 pending 0x2215140
const char * ResolutionEffectCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215140: lea    rax,[rip+0xc2b611]        # 2e40758 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xab38>
    0x2215147: ret
    */
    xp2::unimplemented(0x2215140);
}

// XP2 pending 0x2215150
const char * ResolutionEffectCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215150: lea    rax,[rip+0xc2b628]        # 2e4077f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xab5f>
    0x2215157: ret
    */
    xp2::unimplemented(0x2215150);
}

} // namespace xp2::GameCore::Definition
