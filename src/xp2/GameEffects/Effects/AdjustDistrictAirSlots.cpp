#include "xp2/GameEffects/Effects/AdjustDistrictAirSlots.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234a0c0
const char * AdjustDistrictAirSlots::GetTypeName() {
    /* XP2 assembly
    0x234a0c0: lea    rax,[rip+0xb4d7db]        # 2e978a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2172>
    0x234a0c7: ret
    */
    xp2::unimplemented(0x234a0c0);
}

// XP2 pending 0x234a0d0
void AdjustDistrictAirSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a0d0: ret
    */
    xp2::unimplemented(0x234a0d0);
}

// XP2 pending 0x2431860
AdjustDistrictAirSlots::~AdjustDistrictAirSlots() {
    /* XP2 assembly
    0x2431860: push   rbx
    0x2431861: mov    rbx,rdi
    0x2431864: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431869: mov    rdi,rbx
    0x243186c: pop    rbx
    0x243186d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431860);
}

// XP2 pending 0x2480e30
AdjustDistrictAirSlots::AdjustDistrictAirSlots() {
    /* XP2 assembly
    0x2480e30: push   rbx
    0x2480e31: mov    rbx,rdi
    0x2480e34: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2480e39: mov    rax,QWORD PTR [rip+0x16929b0]        # 3b137f0 <vtable for GameEffects::Effects::AdjustDistrictAirSlots+0xd7268>
    0x2480e40: add    rax,0x10
    0x2480e44: mov    QWORD PTR [rbx],rax
    0x2480e47: pop    rbx
    0x2480e48: ret
    */
    xp2::unimplemented(0x2480e30);
}

} // namespace xp2::GameEffects::Effects
