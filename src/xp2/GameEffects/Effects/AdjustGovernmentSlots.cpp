#include "xp2/GameEffects/Effects/AdjustGovernmentSlots.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d0a30
const char * AdjustGovernmentSlots::GetTypeName() {
    /* XP2 assembly
    0x23d0a30: lea    rax,[rip+0xa41cb1]        # 2e126e8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc38>
    0x23d0a37: ret
    */
    xp2::unimplemented(0x23d0a30);
}

// XP2 pending 0x23d0a40
void AdjustGovernmentSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d0a40: ret
    */
    xp2::unimplemented(0x23d0a40);
}

// XP2 pending 0x2437990
// XP2 pending 0x24379c0
AdjustGovernmentSlots::~AdjustGovernmentSlots() {
    /* XP2 assembly
    0x2437990: push   rbx
    0x2437991: mov    rbx,rdi
    0x2437994: mov    rax,QWORD PTR [rip+0x16d2435]        # 3b09dd0 <vtable for GameEffects::Effects::AdjustGovernmentSlots+0xb01e8>
    0x243799b: add    rax,0x10
    0x243799f: mov    QWORD PTR [rbx],rax
    0x24379a2: lea    rdi,[rbx+0x28]
    0x24379a6: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24379ab: lea    rdi,[rbx+0x10]
    0x24379af: call   1e46020 <Types::Vector<GameCore::GovernmentSlotTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24379b4: mov    rdi,rbx
    0x24379b7: pop    rbx
    0x24379b8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24379c0: push   rbx
    0x24379c1: mov    rbx,rdi
    0x24379c4: call   1f6a090 <GameEffects::Effects::AdjustGovernmentSlots::~AdjustGovernmentSlots()@plt>
    0x24379c9: mov    rdi,rbx
    0x24379cc: pop    rbx
    0x24379cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437990);
}

// XP2 pending 0x25f3b80
AdjustGovernmentSlots::AdjustGovernmentSlots() {
    /* XP2 assembly
    0x25f3b80: push   r15
    0x25f3b82: push   r14
    0x25f3b84: push   rbx
    0x25f3b85: mov    rbx,rdi
    0x25f3b88: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f3b8d: mov    rax,QWORD PTR [rip+0x151623c]        # 3b09dd0 <vtable for GameEffects::Effects::AdjustGovernmentSlots+0xb01e8>
    0x25f3b94: add    rax,0x10
    0x25f3b98: mov    QWORD PTR [rbx],rax
    0x25f3b9b: lea    r14,[rbx+0x10]
    0x25f3b9f: mov    rdi,r14
    0x25f3ba2: call   1f3d870 <Types::Vector<GameCore::GovernmentSlotTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x25f3ba7: lea    rdi,[rbx+0x28]
    0x25f3bab: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x25f3bb0: pop    rbx
    0x25f3bb1: pop    r14
    0x25f3bb3: pop    r15
    0x25f3bb5: ret
    0x25f3bb6: mov    r15,rax
    0x25f3bb9: mov    rdi,r14
    0x25f3bbc: call   1e46020 <Types::Vector<GameCore::GovernmentSlotTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x25f3bc1: jmp    25f3bc6
    0x25f3bc3: mov    r15,rax
    0x25f3bc6: mov    rdi,rbx
    0x25f3bc9: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x25f3bce: mov    rdi,r15
    0x25f3bd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25f3b80);
}

} // namespace xp2::GameEffects::Effects
