#include "xp2/GameEffects/Effects/AdjustCityAttacksPerTurn.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2a80
const char * AdjustCityAttacksPerTurn::GetTypeName() {
    /* XP2 assembly
    0x23a2a80: lea    rax,[rip+0xa6f319]        # 2e11da0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2f0>
    0x23a2a87: ret
    */
    xp2::unimplemented(0x23a2a80);
}

// XP2 pending 0x23a2a90
void AdjustCityAttacksPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2a90: ret
    */
    xp2::unimplemented(0x23a2a90);
}

// XP2 pending 0x2435a30
AdjustCityAttacksPerTurn::~AdjustCityAttacksPerTurn() {
    /* XP2 assembly
    0x2435a30: push   rbx
    0x2435a31: mov    rbx,rdi
    0x2435a34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a39: mov    rdi,rbx
    0x2435a3c: pop    rbx
    0x2435a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435a30);
}

// XP2 pending 0x2578770
AdjustCityAttacksPerTurn::AdjustCityAttacksPerTurn() {
    /* XP2 assembly
    0x2578770: push   rbx
    0x2578771: mov    rbx,rdi
    0x2578774: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2578779: mov    rax,QWORD PTR [rip+0x1598938]        # 3b110b8 <vtable for GameEffects::Effects::AdjustCityAttacksPerTurn+0xc09a0>
    0x2578780: add    rax,0x10
    0x2578784: mov    QWORD PTR [rbx],rax
    0x2578787: pop    rbx
    0x2578788: ret
    */
    xp2::unimplemented(0x2578770);
}

} // namespace xp2::GameEffects::Effects
