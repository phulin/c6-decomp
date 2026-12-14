#include "xp2/GameEffects/Effects/AdjustUnitConvertsBarbarians.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23568b0
const char * AdjustUnitConvertsBarbarians::GetTypeName() {
    /* XP2 assembly
    0x23568b0: lea    rax,[rip+0xb4232b]        # 2e98be2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34b2>
    0x23568b7: ret
    */
    xp2::unimplemented(0x23568b0);
}

// XP2 pending 0x23568c0
void AdjustUnitConvertsBarbarians::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23568c0: ret
    */
    xp2::unimplemented(0x23568c0);
}

// XP2 pending 0x2432d40
// XP2 pending 0x2432d70
AdjustUnitConvertsBarbarians::~AdjustUnitConvertsBarbarians() {
    /* XP2 assembly
    0x2432d40: push   rbx
    0x2432d41: mov    rbx,rdi
    0x2432d44: mov    rax,QWORD PTR [rip+0x16e790d]        # 3b1a658 <vtable for GameEffects::Effects::AdjustUnitConvertsBarbarians+0xd82a0>
    0x2432d4b: add    rax,0x10
    0x2432d4f: mov    QWORD PTR [rbx],rax
    0x2432d52: lea    rdi,[rbx+0x10]
    0x2432d56: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2432d5b: mov    rdi,rbx
    0x2432d5e: pop    rbx
    0x2432d5f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2432d70: push   rbx
    0x2432d71: mov    rbx,rdi
    0x2432d74: call   1e7f340 <GameEffects::Effects::AdjustUnitConvertsBarbarians::~AdjustUnitConvertsBarbarians()@plt>
    0x2432d79: mov    rdi,rbx
    0x2432d7c: pop    rbx
    0x2432d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432d40);
}

// XP2 pending 0x24b4710
AdjustUnitConvertsBarbarians::AdjustUnitConvertsBarbarians() {
    /* XP2 assembly
    0x24b4710: push   rbx
    0x24b4711: mov    rbx,rdi
    0x24b4714: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b4719: mov    rax,QWORD PTR [rip+0x1665f38]        # 3b1a658 <vtable for GameEffects::Effects::AdjustUnitConvertsBarbarians+0xd82a0>
    0x24b4720: add    rax,0x10
    0x24b4724: mov    QWORD PTR [rbx],rax
    0x24b4727: xorps  xmm0,xmm0
    0x24b472a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b472e: pop    rbx
    0x24b472f: ret
    */
    xp2::unimplemented(0x24b4710);
}

} // namespace xp2::GameEffects::Effects
