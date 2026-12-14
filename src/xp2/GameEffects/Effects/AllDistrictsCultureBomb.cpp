#include "xp2/GameEffects/Effects/AllDistrictsCultureBomb.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d8ac0
const char * AllDistrictsCultureBomb::GetTypeName() {
    /* XP2 assembly
    0x23d8ac0: lea    rax,[rip+0xacb478]        # 2ea3f3f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe80f>
    0x23d8ac7: ret
    */
    xp2::unimplemented(0x23d8ac0);
}

// XP2 pending 0x23d8ad0
void AllDistrictsCultureBomb::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8ad0: ret
    */
    xp2::unimplemented(0x23d8ad0);
}

// XP2 pending 0x2438720
AllDistrictsCultureBomb::~AllDistrictsCultureBomb() {
    /* XP2 assembly
    0x2438720: push   rbx
    0x2438721: mov    rbx,rdi
    0x2438724: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438729: mov    rdi,rbx
    0x243872c: pop    rbx
    0x243872d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438720);
}

// XP2 pending 0x2616910
AllDistrictsCultureBomb::AllDistrictsCultureBomb() {
    /* XP2 assembly
    0x2616910: push   rbx
    0x2616911: mov    rbx,rdi
    0x2616914: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2616919: mov    rax,QWORD PTR [rip+0x14fafd0]        # 3b118f0 <vtable for GameEffects::Effects::AllDistrictsCultureBomb+0xb3c98>
    0x2616920: add    rax,0x10
    0x2616924: mov    QWORD PTR [rbx],rax
    0x2616927: pop    rbx
    0x2616928: ret
    */
    xp2::unimplemented(0x2616910);
}

} // namespace xp2::GameEffects::Effects
