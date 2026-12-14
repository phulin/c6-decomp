#include "xp2/GameEffects/Effects/AdjustMultiplyTreasury.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234dc20
const char * AdjustMultiplyTreasury::GetTypeName() {
    /* XP2 assembly
    0x234dc20: lea    rax,[rip+0xb4a1c4]        # 2e97deb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x26bb>
    0x234dc27: ret
    */
    xp2::unimplemented(0x234dc20);
}

// XP2 pending 0x234dc30
void AdjustMultiplyTreasury::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234dc30: ret
    */
    xp2::unimplemented(0x234dc30);
}

// XP2 pending 0x2431f20
AdjustMultiplyTreasury::~AdjustMultiplyTreasury() {
    /* XP2 assembly
    0x2431f20: push   rbx
    0x2431f21: mov    rbx,rdi
    0x2431f24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f29: mov    rdi,rbx
    0x2431f2c: pop    rbx
    0x2431f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431f20);
}

// XP2 pending 0x2491670
AdjustMultiplyTreasury::AdjustMultiplyTreasury() {
    /* XP2 assembly
    0x2491670: push   rbx
    0x2491671: mov    rbx,rdi
    0x2491674: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2491679: mov    rax,QWORD PTR [rip+0x168cde8]        # 3b1e468 <vtable for GameEffects::Effects::AdjustMultiplyTreasury+0xe0030>
    0x2491680: add    rax,0x10
    0x2491684: mov    QWORD PTR [rbx],rax
    0x2491687: add    rbx,0x8
    0x249168b: mov    rdi,rbx
    0x249168e: pop    rbx
    0x249168f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2491670);
}

} // namespace xp2::GameEffects::Effects
