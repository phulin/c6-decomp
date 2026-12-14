#include "xp2/GameEffects/Effects/AdjustCityRangedStrike.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23478a0
const char * AdjustCityRangedStrike::GetTypeName() {
    /* XP2 assembly
    0x23478a0: lea    rax,[rip+0xaca7c4]        # 2e1206b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5bb>
    0x23478a7: ret
    */
    xp2::unimplemented(0x23478a0);
}

// XP2 pending 0x23478b0
void AdjustCityRangedStrike::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23478b0: ret
    */
    xp2::unimplemented(0x23478b0);
}

// XP2 pending 0x2431440
AdjustCityRangedStrike::~AdjustCityRangedStrike() {
    /* XP2 assembly
    0x2431440: push   rbx
    0x2431441: mov    rbx,rdi
    0x2431444: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431449: mov    rdi,rbx
    0x243144c: pop    rbx
    0x243144d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431440);
}

// XP2 pending 0x24779d0
AdjustCityRangedStrike::AdjustCityRangedStrike() {
    /* XP2 assembly
    0x24779d0: push   rbx
    0x24779d1: mov    rbx,rdi
    0x24779d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24779d9: mov    rax,QWORD PTR [rip+0x169fa90]        # 3b17470 <vtable for GameEffects::Effects::AdjustCityRangedStrike+0xdbfb8>
    0x24779e0: add    rax,0x10
    0x24779e4: mov    QWORD PTR [rbx],rax
    0x24779e7: pop    rbx
    0x24779e8: ret
    */
    xp2::unimplemented(0x24779d0);
}

} // namespace xp2::GameEffects::Effects
