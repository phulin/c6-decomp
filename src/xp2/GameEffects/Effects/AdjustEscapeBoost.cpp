#include "xp2/GameEffects/Effects/AdjustEscapeBoost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234b5c0
const char * AdjustEscapeBoost::GetTypeName() {
    /* XP2 assembly
    0x234b5c0: lea    rax,[rip+0xb4c517]        # 2e97ade <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23ae>
    0x234b5c7: ret
    */
    xp2::unimplemented(0x234b5c0);
}

// XP2 pending 0x234b5d0
void AdjustEscapeBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b5d0: ret
    */
    xp2::unimplemented(0x234b5d0);
}

// XP2 pending 0x2431ae0
AdjustEscapeBoost::~AdjustEscapeBoost() {
    /* XP2 assembly
    0x2431ae0: push   rbx
    0x2431ae1: mov    rbx,rdi
    0x2431ae4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ae9: mov    rdi,rbx
    0x2431aec: pop    rbx
    0x2431aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431ae0);
}

// XP2 pending 0x24879d0
AdjustEscapeBoost::AdjustEscapeBoost() {
    /* XP2 assembly
    0x24879d0: push   rbx
    0x24879d1: mov    rbx,rdi
    0x24879d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24879d9: mov    rax,QWORD PTR [rip+0x168d7a8]        # 3b15188 <vtable for GameEffects::Effects::AdjustEscapeBoost+0xd7f60>
    0x24879e0: add    rax,0x10
    0x24879e4: mov    QWORD PTR [rbx],rax
    0x24879e7: pop    rbx
    0x24879e8: ret
    */
    xp2::unimplemented(0x24879d0);
}

} // namespace xp2::GameEffects::Effects
