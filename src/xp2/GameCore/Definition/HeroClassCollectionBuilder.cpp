#include "xp2/GameCore/Definition/HeroClassCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fea00
GameCore::Definition::HeroClass * HeroClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fea00: push   r14
    0x21fea02: push   rbx
    0x21fea03: push   rax
    0x21fea04: mov    rbx,rdi
    0x21fea07: mov    edi,0x98
    0x21fea0c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fea11: mov    r14,rax
    0x21fea14: xorps  xmm0,xmm0
    0x21fea17: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21fea1f: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21fea24: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21fea29: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21fea2e: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fea33: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fea38: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fea3d: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fea42: movaps XMMWORD PTR [r14],xmm0
    0x21fea46: mov    QWORD PTR [r14+0x90],0x0
    0x21fea51: mov    rdi,r14
    0x21fea54: call   1e87b30 <GameCore::Definition::HeroClass::HeroClass()@plt>
    0x21fea59: mov    rax,QWORD PTR [rbx]
    0x21fea5c: xor    esi,esi
    0x21fea5e: mov    rdi,rbx
    0x21fea61: call   QWORD PTR [rax+0xf8]
    0x21fea67: mov    rdi,r14
    0x21fea6a: mov    esi,eax
    0x21fea6c: call   1f77390 <GameCore::Definition::HeroClass::SetDatabaseRowId(int)@plt>
    0x21fea71: mov    rax,QWORD PTR [rbx]
    0x21fea74: mov    esi,0x1
    0x21fea79: mov    rdi,rbx
    0x21fea7c: call   QWORD PTR [rax+0xd0]
    0x21fea82: cmp    eax,0x5
    0x21fea85: jne    21fea8e
    0x21fea87: xor    esi,esi
    0x21fea89: mov    rdi,r14
    0x21fea8c: jmp    21feaa5
    0x21fea8e: mov    rax,QWORD PTR [rbx]
    0x21fea91: mov    esi,0x1
    0x21fea96: mov    rdi,rbx
    0x21fea99: call   QWORD PTR [rax+0xe8]
    0x21fea9f: mov    rdi,r14
    0x21feaa2: mov    rsi,rax
    0x21feaa5: call   1ef31e0 <GameCore::Definition::HeroClass::SetArtifactGreatWorkType(char const*)@plt>
    0x21feaaa: mov    rax,QWORD PTR [rbx]
    0x21feaad: mov    esi,0x2
    0x21feab2: mov    rdi,rbx
    0x21feab5: call   QWORD PTR [rax+0xe8]
    0x21feabb: mov    rdi,r14
    0x21feabe: mov    rsi,rax
    0x21feac1: call   1e44bf0 <GameCore::Definition::HeroClass::SetCreationProjectType(char const*)@plt>
    0x21feac6: mov    rax,QWORD PTR [rbx]
    0x21feac9: mov    esi,0x3
    0x21feace: mov    rdi,rbx
    0x21fead1: call   QWORD PTR [rax+0xe8]
    0x21fead7: mov    rdi,r14
    0x21feada: mov    rsi,rax
    0x21feadd: call   1f4b040 <GameCore::Definition::HeroClass::SetDescription(char const*)@plt>
    0x21feae2: mov    rax,QWORD PTR [rbx]
    0x21feae5: mov    esi,0x4
    0x21feaea: mov    rdi,rbx
    0x21feaed: call   QWORD PTR [rax+0xd0]
    0x21feaf3: cmp    eax,0x5
    0x21feaf6: jne    21feaff
    0x21feaf8: xor    esi,esi
    0x21feafa: mov    rdi,r14
    0x21feafd: jmp    21feb16
    0x21feaff: mov    rax,QWORD PTR [rbx]
    0x21feb02: mov    esi,0x4
    0x21feb07: mov    rdi,rbx
    0x21feb0a: call   QWORD PTR [rax+0xe8]
    0x21feb10: mov    rdi,r14
    0x21feb13: mov    rsi,rax
    0x21feb16: call   1f00a50 <GameCore::Definition::HeroClass::SetDiscoveryMinEraType(char const*)@plt>
    0x21feb1b: mov    rax,QWORD PTR [rbx]
    0x21feb1e: mov    esi,0x5
    0x21feb23: mov    rdi,rbx
    0x21feb26: call   QWORD PTR [rax+0xd0]
    0x21feb2c: cmp    eax,0x5
    0x21feb2f: jne    21feb38
    0x21feb31: xor    esi,esi
    0x21feb33: mov    rdi,r14
    0x21feb36: jmp    21feb4f
    0x21feb38: mov    rax,QWORD PTR [rbx]
    0x21feb3b: mov    esi,0x5
    0x21feb40: mov    rdi,rbx
    0x21feb43: call   QWORD PTR [rax+0xe8]
    0x21feb49: mov    rdi,r14
    0x21feb4c: mov    rsi,rax
    0x21feb4f: call   1fa71d0 <GameCore::Definition::HeroClass::SetEpicGreatWorkType(char const*)@plt>
    0x21feb54: mov    rax,QWORD PTR [rbx]
    0x21feb57: mov    esi,0x6
    0x21feb5c: mov    rdi,rbx
    0x21feb5f: call   QWORD PTR [rax+0xe8]
    0x21feb65: mov    rdi,r14
    0x21feb68: mov    rsi,rax
    0x21feb6b: call   1f75d40 <GameCore::Definition::HeroClass::SetHeroClassType(char const*)@plt>
    0x21feb70: mov    rax,QWORD PTR [rbx]
    0x21feb73: mov    esi,0x7
    0x21feb78: mov    rdi,rbx
    0x21feb7b: call   QWORD PTR [rax+0xe8]
    0x21feb81: mov    rdi,r14
    0x21feb84: mov    rsi,rax
    0x21feb87: call   1f0f010 <GameCore::Definition::HeroClass::SetName(char const*)@plt>
    0x21feb8c: mov    rax,QWORD PTR [rbx]
    0x21feb8f: mov    esi,0x8
    0x21feb94: mov    rdi,rbx
    0x21feb97: call   QWORD PTR [rax+0xe8]
    0x21feb9d: mov    rdi,r14
    0x21feba0: mov    rsi,rax
    0x21feba3: call   1e39090 <GameCore::Definition::HeroClass::SetUnitType(char const*)@plt>
    0x21feba8: mov    rax,r14
    0x21febab: add    rsp,0x8
    0x21febaf: pop    rbx
    0x21febb0: pop    r14
    0x21febb2: ret
    0x21febb3: mov    rbx,rax
    0x21febb6: mov    rdi,r14
    0x21febb9: call   1e79f60 <operator delete(void*)@plt>
    0x21febbe: mov    rdi,rbx
    0x21febc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fea00);
}

// XP2 pending 0x21febd0
const char * HeroClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21febd0: lea    rax,[rip+0xc3df8b]        # 2e3cb62 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6f42>
    0x21febd7: ret
    */
    xp2::unimplemented(0x21febd0);
}

// XP2 pending 0x21febe0
const char * HeroClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21febe0: lea    rax,[rip+0xc3df9c]        # 2e3cb83 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6f63>
    0x21febe7: ret
    */
    xp2::unimplemented(0x21febe0);
}

} // namespace xp2::GameCore::Definition
