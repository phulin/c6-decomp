#include "xp2/GameCore/Definition/GreatWork_ImprovementTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fde60
GameCore::Definition::GreatWork_ImprovementType * GreatWork_ImprovementTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fde60: push   r14
    0x21fde62: push   rbx
    0x21fde63: push   rax
    0x21fde64: mov    rbx,rdi
    0x21fde67: mov    edi,0x50
    0x21fde6c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fde71: mov    r14,rax
    0x21fde74: xorps  xmm0,xmm0
    0x21fde77: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fde7c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fde81: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fde86: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fde8b: movaps XMMWORD PTR [r14],xmm0
    0x21fde8f: mov    rdi,r14
    0x21fde92: call   1f97940 <GameCore::Definition::GreatWork_ImprovementType::GreatWork_ImprovementType()@plt>
    0x21fde97: mov    rax,QWORD PTR [rbx]
    0x21fde9a: xor    esi,esi
    0x21fde9c: mov    rdi,rbx
    0x21fde9f: call   QWORD PTR [rax+0xf8]
    0x21fdea5: mov    rdi,r14
    0x21fdea8: mov    esi,eax
    0x21fdeaa: call   1e06970 <GameCore::Definition::GreatWork_ImprovementType::SetDatabaseRowId(int)@plt>
    0x21fdeaf: mov    rax,QWORD PTR [rbx]
    0x21fdeb2: mov    esi,0x1
    0x21fdeb7: mov    rdi,rbx
    0x21fdeba: call   QWORD PTR [rax+0xe8]
    0x21fdec0: mov    rdi,r14
    0x21fdec3: mov    rsi,rax
    0x21fdec6: call   1eea720 <GameCore::Definition::GreatWork_ImprovementType::SetGreatWorkType(char const*)@plt>
    0x21fdecb: mov    rax,QWORD PTR [rbx]
    0x21fdece: mov    esi,0x2
    0x21fded3: mov    rdi,rbx
    0x21fded6: call   QWORD PTR [rax+0xd0]
    0x21fdedc: cmp    eax,0x5
    0x21fdedf: jne    21fdee8
    0x21fdee1: xor    esi,esi
    0x21fdee3: mov    rdi,r14
    0x21fdee6: jmp    21fdeff
    0x21fdee8: mov    rax,QWORD PTR [rbx]
    0x21fdeeb: mov    esi,0x2
    0x21fdef0: mov    rdi,rbx
    0x21fdef3: call   QWORD PTR [rax+0xe8]
    0x21fdef9: mov    rdi,r14
    0x21fdefc: mov    rsi,rax
    0x21fdeff: call   1e8a650 <GameCore::Definition::GreatWork_ImprovementType::SetImprovementType(char const*)@plt>
    0x21fdf04: mov    rax,QWORD PTR [rbx]
    0x21fdf07: mov    esi,0x3
    0x21fdf0c: mov    rdi,rbx
    0x21fdf0f: call   QWORD PTR [rax+0xd0]
    0x21fdf15: cmp    eax,0x5
    0x21fdf18: jne    21fdf21
    0x21fdf1a: xor    esi,esi
    0x21fdf1c: mov    rdi,r14
    0x21fdf1f: jmp    21fdf38
    0x21fdf21: mov    rax,QWORD PTR [rbx]
    0x21fdf24: mov    esi,0x3
    0x21fdf29: mov    rdi,rbx
    0x21fdf2c: call   QWORD PTR [rax+0xe8]
    0x21fdf32: mov    rdi,r14
    0x21fdf35: mov    rsi,rax
    0x21fdf38: call   1f7a2d0 <GameCore::Definition::GreatWork_ImprovementType::SetResourceType(char const*)@plt>
    0x21fdf3d: mov    rax,r14
    0x21fdf40: add    rsp,0x8
    0x21fdf44: pop    rbx
    0x21fdf45: pop    r14
    0x21fdf47: ret
    0x21fdf48: mov    rbx,rax
    0x21fdf4b: mov    rdi,r14
    0x21fdf4e: call   1e79f60 <operator delete(void*)@plt>
    0x21fdf53: mov    rdi,rbx
    0x21fdf56: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fde60);
}

// XP2 pending 0x21fdf60
const char * GreatWork_ImprovementTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fdf60: lea    rax,[rip+0xc3e891]        # 2e3c7f8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6bd8>
    0x21fdf67: ret
    */
    xp2::unimplemented(0x21fdf60);
}

// XP2 pending 0x21fdf70
const char * GreatWork_ImprovementTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fdf70: lea    rax,[rip+0xc3e8b1]        # 2e3c828 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6c08>
    0x21fdf77: ret
    */
    xp2::unimplemented(0x21fdf70);
}

} // namespace xp2::GameCore::Definition
