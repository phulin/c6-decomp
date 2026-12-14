#include "xp2/GameEffects/Effects/AdjustPlayerTokenOnFirstMeeting.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2350ab0
const char * AdjustPlayerTokenOnFirstMeeting::GetTypeName() {
    /* XP2 assembly
    0x2350ab0: lea    rax,[rip+0xb478dc]        # 2e98393 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2c63>
    0x2350ab7: ret
    */
    xp2::unimplemented(0x2350ab0);
}

// XP2 pending 0x2350ac0
void AdjustPlayerTokenOnFirstMeeting::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350ac0: ret
    */
    xp2::unimplemented(0x2350ac0);
}

// XP2 pending 0x2432410
AdjustPlayerTokenOnFirstMeeting::~AdjustPlayerTokenOnFirstMeeting() {
    /* XP2 assembly
    0x2432410: push   rbx
    0x2432411: mov    rbx,rdi
    0x2432414: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432419: mov    rdi,rbx
    0x243241c: pop    rbx
    0x243241d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432410);
}

// XP2 pending 0x249dac0
AdjustPlayerTokenOnFirstMeeting::AdjustPlayerTokenOnFirstMeeting() {
    /* XP2 assembly
    0x249dac0: push   rbx
    0x249dac1: mov    rbx,rdi
    0x249dac4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249dac9: mov    rax,QWORD PTR [rip+0x1681be8]        # 3b1f6b8 <vtable for GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting+0xdfc10>
    0x249dad0: add    rax,0x10
    0x249dad4: mov    QWORD PTR [rbx],rax
    0x249dad7: pop    rbx
    0x249dad8: ret
    */
    xp2::unimplemented(0x249dac0);
}

} // namespace xp2::GameEffects::Effects
