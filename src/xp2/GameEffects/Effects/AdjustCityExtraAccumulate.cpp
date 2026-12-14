#include "xp2/GameEffects/Effects/AdjustCityExtraAccumulate.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce6f0
const char * AdjustCityExtraAccumulate::GetTypeName() {
    /* XP2 assembly
    0x23ce6f0: lea    rax,[rip+0xa43763]        # 2e11e5a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3aa>
    0x23ce6f7: ret
    */
    xp2::unimplemented(0x23ce6f0);
}

// XP2 pending 0x23ce700
void AdjustCityExtraAccumulate::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce700: ret
    */
    xp2::unimplemented(0x23ce700);
}

// XP2 pending 0x24375b0
AdjustCityExtraAccumulate::~AdjustCityExtraAccumulate() {
    /* XP2 assembly
    0x24375b0: push   rbx
    0x24375b1: mov    rbx,rdi
    0x24375b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24375b9: mov    rdi,rbx
    0x24375bc: pop    rbx
    0x24375bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24375b0);
}

// XP2 pending 0x25e94c0
AdjustCityExtraAccumulate::AdjustCityExtraAccumulate() {
    /* XP2 assembly
    0x25e94c0: push   rbx
    0x25e94c1: mov    rbx,rdi
    0x25e94c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e94c9: mov    rax,QWORD PTR [rip+0x15271b8]        # 3b10688 <vtable for GameEffects::Effects::AdjustCityExtraAccumulate+0xb7de0>
    0x25e94d0: add    rax,0x10
    0x25e94d4: mov    QWORD PTR [rbx],rax
    0x25e94d7: pop    rbx
    0x25e94d8: ret
    */
    xp2::unimplemented(0x25e94c0);
}

} // namespace xp2::GameEffects::Effects
