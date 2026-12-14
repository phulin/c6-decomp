#include "xp2/GameEffects/Effects/AdjustPlayerValidImprovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2352150
const char * AdjustPlayerValidImprovement::GetTypeName() {
    /* XP2 assembly
    0x2352150: lea    rax,[rip+0xb46484]        # 2e985db <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2eab>
    0x2352157: ret
    */
    xp2::unimplemented(0x2352150);
}

// XP2 pending 0x2352160
void AdjustPlayerValidImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352160: ret
    */
    xp2::unimplemented(0x2352160);
}

// XP2 pending 0x2432630
// XP2 pending 0x2432660
AdjustPlayerValidImprovement::~AdjustPlayerValidImprovement() {
    /* XP2 assembly
    0x2432630: push   rbx
    0x2432631: mov    rbx,rdi
    0x2432634: mov    rax,QWORD PTR [rip+0x16e4dbd]        # 3b173f8 <vtable for GameEffects::Effects::AdjustPlayerValidImprovement+0xd6eb0>
    0x243263b: add    rax,0x10
    0x243263f: mov    QWORD PTR [rbx],rax
    0x2432642: lea    rdi,[rbx+0x8]
    0x2432646: call   1e9b0e0 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243264b: mov    rdi,rbx
    0x243264e: pop    rbx
    0x243264f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2432660: push   rbx
    0x2432661: mov    rbx,rdi
    0x2432664: call   1fa8550 <GameEffects::Effects::AdjustPlayerValidImprovement::~AdjustPlayerValidImprovement()@plt>
    0x2432669: mov    rdi,rbx
    0x243266c: pop    rbx
    0x243266d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432630);
}

// XP2 pending 0x24a37e0
AdjustPlayerValidImprovement::AdjustPlayerValidImprovement() {
    /* XP2 assembly
    0x24a37e0: push   r14
    0x24a37e2: push   rbx
    0x24a37e3: push   rax
    0x24a37e4: mov    rbx,rdi
    0x24a37e7: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a37ec: mov    rax,QWORD PTR [rip+0x1673c05]        # 3b173f8 <vtable for GameEffects::Effects::AdjustPlayerValidImprovement+0xd6eb0>
    0x24a37f3: add    rax,0x10
    0x24a37f7: mov    QWORD PTR [rbx],rax
    0x24a37fa: lea    rdi,[rbx+0x8]
    0x24a37fe: call   1ee75b0 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24a3803: add    rsp,0x8
    0x24a3807: pop    rbx
    0x24a3808: pop    r14
    0x24a380a: ret
    0x24a380b: mov    r14,rax
    0x24a380e: mov    rdi,rbx
    0x24a3811: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24a3816: mov    rdi,r14
    0x24a3819: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x24a37e0);
}

} // namespace xp2::GameEffects::Effects
