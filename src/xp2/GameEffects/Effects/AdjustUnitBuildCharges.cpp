#include "xp2/GameEffects/Effects/AdjustUnitBuildCharges.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2355890
const char * AdjustUnitBuildCharges::GetTypeName() {
    /* XP2 assembly
    0x2355890: lea    rax,[rip+0xabd87d]        # 2e13114 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1664>
    0x2355897: ret
    */
    xp2::unimplemented(0x2355890);
}

// XP2 pending 0x23558a0
void AdjustUnitBuildCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23558a0: ret
    */
    xp2::unimplemented(0x23558a0);
}

// XP2 pending 0x2432c10
// XP2 pending 0x2432c40
AdjustUnitBuildCharges::~AdjustUnitBuildCharges() {
    /* XP2 assembly
    0x2432c10: push   rbx
    0x2432c11: mov    rbx,rdi
    0x2432c14: mov    rax,QWORD PTR [rip+0x16ec6ed]        # 3b1f308 <vtable for GameEffects::Effects::AdjustUnitBuildCharges+0xdd450>
    0x2432c1b: add    rax,0x10
    0x2432c1f: mov    QWORD PTR [rbx],rax
    0x2432c22: lea    rdi,[rbx+0x10]
    0x2432c26: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2432c2b: mov    rdi,rbx
    0x2432c2e: pop    rbx
    0x2432c2f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2432c40: push   rbx
    0x2432c41: mov    rbx,rdi
    0x2432c44: call   1eb3820 <GameEffects::Effects::AdjustUnitBuildCharges::~AdjustUnitBuildCharges()@plt>
    0x2432c49: mov    rdi,rbx
    0x2432c4c: pop    rbx
    0x2432c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432c10);
}

// XP2 pending 0x24b1c00
AdjustUnitBuildCharges::AdjustUnitBuildCharges() {
    /* XP2 assembly
    0x24b1c00: push   rbx
    0x24b1c01: mov    rbx,rdi
    0x24b1c04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b1c09: mov    rax,QWORD PTR [rip+0x166d6f8]        # 3b1f308 <vtable for GameEffects::Effects::AdjustUnitBuildCharges+0xdd450>
    0x24b1c10: add    rax,0x10
    0x24b1c14: mov    QWORD PTR [rbx],rax
    0x24b1c17: xorps  xmm0,xmm0
    0x24b1c1a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b1c1e: pop    rbx
    0x24b1c1f: ret
    */
    xp2::unimplemented(0x24b1c00);
}

} // namespace xp2::GameEffects::Effects
