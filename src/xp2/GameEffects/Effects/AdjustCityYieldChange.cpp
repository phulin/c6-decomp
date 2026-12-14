#include "xp2/GameEffects/Effects/AdjustCityYieldChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2348db0
const char * AdjustCityYieldChange::GetTypeName() {
    /* XP2 assembly
    0x2348db0: lea    rax,[rip+0xac947a]        # 2e12231 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x781>
    0x2348db7: ret
    */
    xp2::unimplemented(0x2348db0);
}

// XP2 pending 0x2348dc0
void AdjustCityYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348dc0: ret
    */
    xp2::unimplemented(0x2348dc0);
}

// XP2 pending 0x2431640
// XP2 pending 0x2431670
AdjustCityYieldChange::~AdjustCityYieldChange() {
    /* XP2 assembly
    0x2431640: push   rbx
    0x2431641: mov    rbx,rdi
    0x2431644: mov    rax,QWORD PTR [rip+0x16e7035]        # 3b18680 <vtable for GameEffects::Effects::AdjustCityYieldChange+0xdc7c8>
    0x243164b: add    rax,0x10
    0x243164f: mov    QWORD PTR [rbx],rax
    0x2431652: lea    rdi,[rbx+0x20]
    0x2431656: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243165b: lea    rdi,[rbx+0x8]
    0x243165f: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2431664: mov    rdi,rbx
    0x2431667: pop    rbx
    0x2431668: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2431670: push   rbx
    0x2431671: mov    rbx,rdi
    0x2431674: call   1f73fb0 <GameEffects::Effects::AdjustCityYieldChange::~AdjustCityYieldChange()@plt>
    0x2431679: mov    rdi,rbx
    0x243167c: pop    rbx
    0x243167d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431640);
}

// XP2 pending 0x247d130
AdjustCityYieldChange::AdjustCityYieldChange() {
    /* XP2 assembly
    0x247d130: push   r15
    0x247d132: push   r14
    0x247d134: push   rbx
    0x247d135: mov    rbx,rdi
    0x247d138: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247d13d: mov    rax,QWORD PTR [rip+0x169b53c]        # 3b18680 <vtable for GameEffects::Effects::AdjustCityYieldChange+0xdc7c8>
    0x247d144: add    rax,0x10
    0x247d148: mov    QWORD PTR [rbx],rax
    0x247d14b: lea    r14,[rbx+0x8]
    0x247d14f: mov    rdi,r14
    0x247d152: call   1e41870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x247d157: lea    rdi,[rbx+0x20]
    0x247d15b: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x247d160: pop    rbx
    0x247d161: pop    r14
    0x247d163: pop    r15
    0x247d165: ret
    0x247d166: mov    r15,rax
    0x247d169: mov    rdi,r14
    0x247d16c: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x247d171: jmp    247d176
    0x247d173: mov    r15,rax
    0x247d176: mov    rdi,rbx
    0x247d179: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x247d17e: mov    rdi,r15
    0x247d181: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x247d130);
}

} // namespace xp2::GameEffects::Effects
