#include "xp2/GameCore/Definition/HeroClassProgressionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fec90
GameCore::Definition::HeroClassProgression * HeroClassProgressionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fec90: push   r15
    0x21fec92: push   r14
    0x21fec94: push   rbx
    0x21fec95: sub    rsp,0x10
    0x21fec99: mov    rbx,rdi
    0x21fec9c: mov    edi,0x50
    0x21feca1: call   1e72570 <operator new(unsigned long)@plt>
    0x21feca6: mov    r14,rax
    0x21feca9: xorps  xmm0,xmm0
    0x21fecac: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fecb1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fecb6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fecbb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fecc0: movaps XMMWORD PTR [r14],xmm0
    0x21fecc4: mov    rdi,r14
    0x21fecc7: call   1f7cfe0 <GameCore::Definition::HeroClassProgression::HeroClassProgression()@plt>
    0x21feccc: mov    rax,QWORD PTR [rbx]
    0x21feccf: xor    esi,esi
    0x21fecd1: mov    rdi,rbx
    0x21fecd4: call   QWORD PTR [rax+0xf8]
    0x21fecda: mov    rdi,r14
    0x21fecdd: mov    esi,eax
    0x21fecdf: call   1f3aa20 <GameCore::Definition::HeroClassProgression::SetDatabaseRowId(int)@plt>
    0x21fece4: mov    rax,QWORD PTR [rbx]
    0x21fece7: mov    esi,0x1
    0x21fecec: mov    rdi,rbx
    0x21fecef: call   QWORD PTR [rax+0xd0]
    0x21fecf5: cmp    eax,0x5
    0x21fecf8: jne    21fed14
    0x21fecfa: mov    QWORD PTR [rsp],0x0
    0x21fed02: lea    r15,[rsp+0x8]
    0x21fed07: mov    rsi,rsp
    0x21fed0a: mov    rdi,r15
    0x21fed0d: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fed12: jmp    21fed38
    0x21fed14: mov    rax,QWORD PTR [rbx]
    0x21fed17: mov    esi,0x1
    0x21fed1c: mov    rdi,rbx
    0x21fed1f: call   QWORD PTR [rax+0xf8]
    0x21fed25: mov    DWORD PTR [rsp],eax
    0x21fed28: lea    r15,[rsp+0x8]
    0x21fed2d: mov    rsi,rsp
    0x21fed30: mov    rdi,r15
    0x21fed33: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fed38: mov    rdi,r14
    0x21fed3b: mov    rsi,r15
    0x21fed3e: call   1e4d3f0 <GameCore::Definition::HeroClassProgression::SetAbilityCharges(GameCore::Optional<int> const&)@plt>
    0x21fed43: mov    rax,QWORD PTR [rbx]
    0x21fed46: mov    esi,0x2
    0x21fed4b: mov    rdi,rbx
    0x21fed4e: call   QWORD PTR [rax+0xd0]
    0x21fed54: cmp    eax,0x5
    0x21fed57: jne    21fed73
    0x21fed59: mov    QWORD PTR [rsp],0x0
    0x21fed61: lea    r15,[rsp+0x8]
    0x21fed66: mov    rsi,rsp
    0x21fed69: mov    rdi,r15
    0x21fed6c: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fed71: jmp    21fed97
    0x21fed73: mov    rax,QWORD PTR [rbx]
    0x21fed76: mov    esi,0x2
    0x21fed7b: mov    rdi,rbx
    0x21fed7e: call   QWORD PTR [rax+0xf8]
    0x21fed84: mov    DWORD PTR [rsp],eax
    0x21fed87: lea    r15,[rsp+0x8]
    0x21fed8c: mov    rsi,rsp
    0x21fed8f: mov    rdi,r15
    0x21fed92: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fed97: mov    rdi,r14
    0x21fed9a: mov    rsi,r15
    0x21fed9d: call   1f727a0 <GameCore::Definition::HeroClassProgression::SetCombatStrength(GameCore::Optional<int> const&)@plt>
    0x21feda2: mov    rax,QWORD PTR [rbx]
    0x21feda5: mov    esi,0x3
    0x21fedaa: mov    rdi,rbx
    0x21fedad: call   QWORD PTR [rax+0xe8]
    0x21fedb3: mov    rdi,r14
    0x21fedb6: mov    rsi,rax
    0x21fedb9: call   1e10cd0 <GameCore::Definition::HeroClassProgression::SetEraType(char const*)@plt>
    0x21fedbe: mov    rax,QWORD PTR [rbx]
    0x21fedc1: mov    esi,0x4
    0x21fedc6: mov    rdi,rbx
    0x21fedc9: call   QWORD PTR [rax+0xe8]
    0x21fedcf: mov    rdi,r14
    0x21fedd2: mov    rsi,rax
    0x21fedd5: call   1e3b8a0 <GameCore::Definition::HeroClassProgression::SetHeroClassType(char const*)@plt>
    0x21fedda: mov    rax,QWORD PTR [rbx]
    0x21feddd: mov    esi,0x5
    0x21fede2: mov    rdi,rbx
    0x21fede5: call   QWORD PTR [rax+0xd0]
    0x21fedeb: cmp    eax,0x5
    0x21fedee: jne    21fee0a
    0x21fedf0: mov    QWORD PTR [rsp],0x0
    0x21fedf8: lea    rbx,[rsp+0x8]
    0x21fedfd: mov    rsi,rsp
    0x21fee00: mov    rdi,rbx
    0x21fee03: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fee08: jmp    21fee2e
    0x21fee0a: mov    rax,QWORD PTR [rbx]
    0x21fee0d: mov    esi,0x5
    0x21fee12: mov    rdi,rbx
    0x21fee15: call   QWORD PTR [rax+0xf8]
    0x21fee1b: mov    DWORD PTR [rsp],eax
    0x21fee1e: lea    rbx,[rsp+0x8]
    0x21fee23: mov    rsi,rsp
    0x21fee26: mov    rdi,rbx
    0x21fee29: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fee2e: mov    rdi,r14
    0x21fee31: mov    rsi,rbx
    0x21fee34: call   1f97150 <GameCore::Definition::HeroClassProgression::SetRangedCombatStrength(GameCore::Optional<int> const&)@plt>
    0x21fee39: mov    rax,r14
    0x21fee3c: add    rsp,0x10
    0x21fee40: pop    rbx
    0x21fee41: pop    r14
    0x21fee43: pop    r15
    0x21fee45: ret
    0x21fee46: mov    rbx,rax
    0x21fee49: mov    rdi,r14
    0x21fee4c: call   1e79f60 <operator delete(void*)@plt>
    0x21fee51: mov    rdi,rbx
    0x21fee54: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fec90);
}

// XP2 pending 0x21fee60
const char * HeroClassProgressionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fee60: lea    rax,[rip+0xc3ddc9]        # 2e3cc30 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7010>
    0x21fee67: ret
    */
    xp2::unimplemented(0x21fee60);
}

// XP2 pending 0x21fee70
const char * HeroClassProgressionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fee70: lea    rax,[rip+0xc3dde4]        # 2e3cc5b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x703b>
    0x21fee77: ret
    */
    xp2::unimplemented(0x21fee70);
}

} // namespace xp2::GameCore::Definition
