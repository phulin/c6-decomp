#include "xp2/GameEffects/Effects/AdjustUnitPurchaseCost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235aae0
const char * AdjustUnitPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x235aae0: lea    rax,[rip+0xb3e8b8]        # 2e9939f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c6f>
    0x235aae7: ret
    */
    xp2::unimplemented(0x235aae0);
}

// XP2 pending 0x235aaf0
void AdjustUnitPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235aaf0: ret
    */
    xp2::unimplemented(0x235aaf0);
}

// XP2 pending 0x24335b0
// XP2 pending 0x24335e0
AdjustUnitPurchaseCost::~AdjustUnitPurchaseCost() {
    /* XP2 assembly
    0x24335b0: push   rbx
    0x24335b1: mov    rbx,rdi
    0x24335b4: mov    rax,QWORD PTR [rip+0x16d9c15]        # 3b0d1d0 <vtable for GameEffects::Effects::AdjustUnitPurchaseCost+0xc8c68>
    0x24335bb: add    rax,0x10
    0x24335bf: mov    QWORD PTR [rbx],rax
    0x24335c2: lea    rdi,[rbx+0x20]
    0x24335c6: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24335cb: lea    rdi,[rbx+0x8]
    0x24335cf: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24335d4: mov    rdi,rbx
    0x24335d7: pop    rbx
    0x24335d8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24335e0: push   rbx
    0x24335e1: mov    rbx,rdi
    0x24335e4: call   1e341f0 <GameEffects::Effects::AdjustUnitPurchaseCost::~AdjustUnitPurchaseCost()@plt>
    0x24335e9: mov    rdi,rbx
    0x24335ec: pop    rbx
    0x24335ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24335b0);
}

// XP2 pending 0x24c6a70
AdjustUnitPurchaseCost::AdjustUnitPurchaseCost() {
    /* XP2 assembly
    0x24c6a70: push   r15
    0x24c6a72: push   r14
    0x24c6a74: push   rbx
    0x24c6a75: mov    rbx,rdi
    0x24c6a78: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24c6a7d: mov    rax,QWORD PTR [rip+0x164674c]        # 3b0d1d0 <vtable for GameEffects::Effects::AdjustUnitPurchaseCost+0xc8c68>
    0x24c6a84: add    rax,0x10
    0x24c6a88: mov    QWORD PTR [rbx],rax
    0x24c6a8b: lea    r14,[rbx+0x8]
    0x24c6a8f: mov    rdi,r14
    0x24c6a92: call   1e66a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24c6a97: lea    rdi,[rbx+0x20]
    0x24c6a9b: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24c6aa0: pop    rbx
    0x24c6aa1: pop    r14
    0x24c6aa3: pop    r15
    0x24c6aa5: ret
    0x24c6aa6: mov    r15,rax
    0x24c6aa9: mov    rdi,r14
    0x24c6aac: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24c6ab1: jmp    24c6ab6
    0x24c6ab3: mov    r15,rax
    0x24c6ab6: mov    rdi,rbx
    0x24c6ab9: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24c6abe: mov    rdi,r15
    0x24c6ac1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x24c6a70);
}

} // namespace xp2::GameEffects::Effects
