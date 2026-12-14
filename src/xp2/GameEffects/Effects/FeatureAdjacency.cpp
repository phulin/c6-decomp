#include "xp2/GameEffects/Effects/FeatureAdjacency.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ad6f0
const char * FeatureAdjacency::GetTypeName() {
    /* XP2 assembly
    0x23ad6f0: lea    rax,[rip+0xa660f1]        # 2e137e8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d38>
    0x23ad6f7: ret
    */
    xp2::unimplemented(0x23ad6f0);
}

// XP2 pending 0x23ad700
void FeatureAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ad700: ret
    */
    xp2::unimplemented(0x23ad700);
}

// XP2 pending 0x2436c30
// XP2 pending 0x2436c60
FeatureAdjacency::~FeatureAdjacency() {
    /* XP2 assembly
    0x2436c30: push   rbx
    0x2436c31: mov    rbx,rdi
    0x2436c34: mov    rax,QWORD PTR [rip+0x16ddad5]        # 3b14710 <vtable for GameEffects::Effects::FeatureAdjacency+0xbf7f8>
    0x2436c3b: add    rax,0x10
    0x2436c3f: mov    QWORD PTR [rbx],rax
    0x2436c42: lea    rdi,[rbx+0x20]
    0x2436c46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2436c4b: mov    rdi,rbx
    0x2436c4e: pop    rbx
    0x2436c4f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436c60: push   rbx
    0x2436c61: mov    rbx,rdi
    0x2436c64: call   1f216d0 <GameEffects::Effects::FeatureAdjacency::~FeatureAdjacency()@plt>
    0x2436c69: mov    rdi,rbx
    0x2436c6c: pop    rbx
    0x2436c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436c30);
}

// XP2 pending 0x259eed0
FeatureAdjacency::FeatureAdjacency() {
    /* XP2 assembly
    0x259eed0: push   r14
    0x259eed2: push   rbx
    0x259eed3: push   rax
    0x259eed4: mov    rbx,rdi
    0x259eed7: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x259eedc: mov    rax,QWORD PTR [rip+0x157582d]        # 3b14710 <vtable for GameEffects::Effects::FeatureAdjacency+0xbf7f8>
    0x259eee3: add    rax,0x10
    0x259eee7: mov    QWORD PTR [rbx],rax
    0x259eeea: lea    rdi,[rbx+0x20]
    0x259eeee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x259eef3: add    rsp,0x8
    0x259eef7: pop    rbx
    0x259eef8: pop    r14
    0x259eefa: ret
    0x259eefb: mov    r14,rax
    0x259eefe: mov    rdi,rbx
    0x259ef01: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x259ef06: mov    rdi,r14
    0x259ef09: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x259eed0);
}

} // namespace xp2::GameEffects::Effects
