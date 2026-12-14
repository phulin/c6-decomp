#include "xp2/GameEffects/Effects/AdjustCityReligionPressure.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3700
const char * AdjustCityReligionPressure::GetTypeName() {
    /* XP2 assembly
    0x23a3700: lea    rax,[rip+0xa6e985]        # 2e1208c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5dc>
    0x23a3707: ret
    */
    xp2::unimplemented(0x23a3700);
}

// XP2 pending 0x23a3710
void AdjustCityReligionPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3710: ret
    */
    xp2::unimplemented(0x23a3710);
}

// XP2 pending 0x2435bd0
AdjustCityReligionPressure::~AdjustCityReligionPressure() {
    /* XP2 assembly
    0x2435bd0: push   rbx
    0x2435bd1: mov    rbx,rdi
    0x2435bd4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435bd9: mov    rdi,rbx
    0x2435bdc: pop    rbx
    0x2435bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435bd0);
}

// XP2 pending 0x257cd90
AdjustCityReligionPressure::AdjustCityReligionPressure() {
    /* XP2 assembly
    0x257cd90: push   rbx
    0x257cd91: mov    rbx,rdi
    0x257cd94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257cd99: mov    rax,QWORD PTR [rip+0x1591040]        # 3b0dde0 <vtable for GameEffects::Effects::AdjustCityReligionPressure+0xbcea8>
    0x257cda0: add    rax,0x10
    0x257cda4: mov    QWORD PTR [rbx],rax
    0x257cda7: pop    rbx
    0x257cda8: ret
    */
    xp2::unimplemented(0x257cd90);
}

} // namespace xp2::GameEffects::Effects
