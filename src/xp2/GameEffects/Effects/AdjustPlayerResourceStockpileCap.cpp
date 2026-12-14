#include "xp2/GameEffects/Effects/AdjustPlayerResourceStockpileCap.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d4620
const char * AdjustPlayerResourceStockpileCap::GetTypeName() {
    /* XP2 assembly
    0x23d4620: lea    rax,[rip+0xa3dfaa]        # 2e125d1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb21>
    0x23d4627: ret
    */
    xp2::unimplemented(0x23d4620);
}

// XP2 pending 0x23d4630
void AdjustPlayerResourceStockpileCap::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4630: ret
    */
    xp2::unimplemented(0x23d4630);
}

// XP2 pending 0x2437f80
AdjustPlayerResourceStockpileCap::~AdjustPlayerResourceStockpileCap() {
    /* XP2 assembly
    0x2437f80: push   rbx
    0x2437f81: mov    rbx,rdi
    0x2437f84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437f89: mov    rdi,rbx
    0x2437f8c: pop    rbx
    0x2437f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437f80);
}

// XP2 pending 0x26030c0
AdjustPlayerResourceStockpileCap::AdjustPlayerResourceStockpileCap() {
    /* XP2 assembly
    0x26030c0: push   rbx
    0x26030c1: mov    rbx,rdi
    0x26030c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26030c9: mov    rax,QWORD PTR [rip+0x150e040]        # 3b11110 <vtable for GameEffects::Effects::AdjustPlayerResourceStockpileCap+0xb58e8>
    0x26030d0: add    rax,0x10
    0x26030d4: mov    QWORD PTR [rbx],rax
    0x26030d7: pop    rbx
    0x26030d8: ret
    */
    xp2::unimplemented(0x26030c0);
}

} // namespace xp2::GameEffects::Effects
