#include "xp2/GameEffects/Effects/AddPlayerProjectAvailability.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344080
const char * AddPlayerProjectAvailability::GetTypeName() {
    /* XP2 assembly
    0x2344080: lea    rax,[rip+0xb530a1]        # 2e97128 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19f8>
    0x2344087: ret
    */
    xp2::unimplemented(0x2344080);
}

// XP2 pending 0x2344090
void AddPlayerProjectAvailability::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344090: ret
    */
    xp2::unimplemented(0x2344090);
}

// XP2 pending 0x2430ed0
AddPlayerProjectAvailability::~AddPlayerProjectAvailability() {
    /* XP2 assembly
    0x2430ed0: push   rbx
    0x2430ed1: mov    rbx,rdi
    0x2430ed4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430ed9: mov    rdi,rbx
    0x2430edc: pop    rbx
    0x2430edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430ed0);
}

// XP2 pending 0x246a560
AddPlayerProjectAvailability::AddPlayerProjectAvailability() {
    /* XP2 assembly
    0x246a560: push   rbx
    0x246a561: mov    rbx,rdi
    0x246a564: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246a569: mov    rax,QWORD PTR [rip+0x169fe20]        # 3b0a390 <vtable for GameEffects::Effects::AddPlayerProjectAvailability+0xd0778>
    0x246a570: add    rax,0x10
    0x246a574: mov    QWORD PTR [rbx],rax
    0x246a577: pop    rbx
    0x246a578: ret
    */
    xp2::unimplemented(0x246a560);
}

} // namespace xp2::GameEffects::Effects
