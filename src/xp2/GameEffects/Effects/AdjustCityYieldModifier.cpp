#include "xp2/GameEffects/Effects/AdjustCityYieldModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23491d0
const char * AdjustCityYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x23491d0: lea    rax,[rip+0xac907a]        # 2e12251 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7a1>
    0x23491d7: ret
    */
    xp2::unimplemented(0x23491d0);
}

// XP2 pending 0x23491e0
void AdjustCityYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23491e0: ret
    */
    xp2::unimplemented(0x23491e0);
}

// XP2 pending 0x24316b0
// XP2 pending 0x24316e0
AdjustCityYieldModifier::~AdjustCityYieldModifier() {
    /* XP2 assembly
    0x24316b0: push   rbx
    0x24316b1: mov    rbx,rdi
    0x24316b4: mov    rax,QWORD PTR [rip+0x16ee595]        # 3b1fc50 <vtable for GameEffects::Effects::AdjustCityYieldModifier+0xe3c58>
    0x24316bb: add    rax,0x10
    0x24316bf: mov    QWORD PTR [rbx],rax
    0x24316c2: lea    rdi,[rbx+0x20]
    0x24316c6: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24316cb: lea    rdi,[rbx+0x8]
    0x24316cf: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24316d4: mov    rdi,rbx
    0x24316d7: pop    rbx
    0x24316d8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24316e0: push   rbx
    0x24316e1: mov    rbx,rdi
    0x24316e4: call   1fb2220 <GameEffects::Effects::AdjustCityYieldModifier::~AdjustCityYieldModifier()@plt>
    0x24316e9: mov    rdi,rbx
    0x24316ec: pop    rbx
    0x24316ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24316b0);
}

// XP2 pending 0x247dc90
AdjustCityYieldModifier::AdjustCityYieldModifier() {
    /* XP2 assembly
    0x247dc90: push   r15
    0x247dc92: push   r14
    0x247dc94: push   rbx
    0x247dc95: mov    rbx,rdi
    0x247dc98: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247dc9d: mov    rax,QWORD PTR [rip+0x16a1fac]        # 3b1fc50 <vtable for GameEffects::Effects::AdjustCityYieldModifier+0xe3c58>
    0x247dca4: add    rax,0x10
    0x247dca8: mov    QWORD PTR [rbx],rax
    0x247dcab: lea    r14,[rbx+0x8]
    0x247dcaf: mov    rdi,r14
    0x247dcb2: call   1e41870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x247dcb7: lea    rdi,[rbx+0x20]
    0x247dcbb: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x247dcc0: pop    rbx
    0x247dcc1: pop    r14
    0x247dcc3: pop    r15
    0x247dcc5: ret
    0x247dcc6: mov    r15,rax
    0x247dcc9: mov    rdi,r14
    0x247dccc: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x247dcd1: jmp    247dcd6
    0x247dcd3: mov    r15,rax
    0x247dcd6: mov    rdi,rbx
    0x247dcd9: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x247dcde: mov    rdi,r15
    0x247dce1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x247dc90);
}

} // namespace xp2::GameEffects::Effects
