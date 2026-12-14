#include "xp2/GameEffects/Effects/AdjustUnitEscortMobility.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357220
const char * AdjustUnitEscortMobility::GetTypeName() {
    /* XP2 assembly
    0x2357220: lea    rax,[rip+0xb41ae9]        # 2e98d10 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x35e0>
    0x2357227: ret
    */
    xp2::unimplemented(0x2357220);
}

// XP2 pending 0x2357230
void AdjustUnitEscortMobility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357230: ret
    */
    xp2::unimplemented(0x2357230);
}

// XP2 pending 0x2432ea0
AdjustUnitEscortMobility::~AdjustUnitEscortMobility() {
    /* XP2 assembly
    0x2432ea0: push   rbx
    0x2432ea1: mov    rbx,rdi
    0x2432ea4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432ea9: mov    rdi,rbx
    0x2432eac: pop    rbx
    0x2432ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432ea0);
}

// XP2 pending 0x24b7230
AdjustUnitEscortMobility::AdjustUnitEscortMobility() {
    /* XP2 assembly
    0x24b7230: push   rbx
    0x24b7231: mov    rbx,rdi
    0x24b7234: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b7239: mov    rax,QWORD PTR [rip+0x166a298]        # 3b214d8 <vtable for GameEffects::Effects::AdjustUnitEscortMobility+0xdec20>
    0x24b7240: add    rax,0x10
    0x24b7244: mov    QWORD PTR [rbx],rax
    0x24b7247: pop    rbx
    0x24b7248: ret
    */
    xp2::unimplemented(0x24b7230);
}

} // namespace xp2::GameEffects::Effects
