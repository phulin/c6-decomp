#include "xp2/GameEffects/Effects/AddReligiousBeliefYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344160
const char * AddReligiousBeliefYield::GetTypeName() {
    /* XP2 assembly
    0x2344160: lea    rax,[rip+0xb52fe8]        # 2e9714f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a1f>
    0x2344167: ret
    */
    xp2::unimplemented(0x2344160);
}

// XP2 pending 0x2344170
void AddReligiousBeliefYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344170: ret
    */
    xp2::unimplemented(0x2344170);
}

// XP2 pending 0x2430ef0
AddReligiousBeliefYield::~AddReligiousBeliefYield() {
    /* XP2 assembly
    0x2430ef0: push   rbx
    0x2430ef1: mov    rbx,rdi
    0x2430ef4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430ef9: mov    rdi,rbx
    0x2430efc: pop    rbx
    0x2430efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430ef0);
}

// XP2 pending 0x246aab0
AddReligiousBeliefYield::AddReligiousBeliefYield() {
    /* XP2 assembly
    0x246aab0: push   rbx
    0x246aab1: mov    rbx,rdi
    0x246aab4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246aab9: mov    rax,QWORD PTR [rip+0x16aa918]        # 3b153d8 <vtable for GameEffects::Effects::AddReligiousBeliefYield+0xdb720>
    0x246aac0: add    rax,0x10
    0x246aac4: mov    QWORD PTR [rbx],rax
    0x246aac7: pop    rbx
    0x246aac8: ret
    */
    xp2::unimplemented(0x246aab0);
}

} // namespace xp2::GameEffects::Effects
