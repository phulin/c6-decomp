#include "xp2/GameEffects/Effects/AdjustDistrictProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234a880
const char * AdjustDistrictProduction::GetTypeName() {
    /* XP2 assembly
    0x234a880: lea    rax,[rip+0xac7b39]        # 2e123c0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x910>
    0x234a887: ret
    */
    xp2::unimplemented(0x234a880);
}

// XP2 pending 0x234a890
void AdjustDistrictProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a890: ret
    */
    xp2::unimplemented(0x234a890);
}

// XP2 pending 0x2431960
AdjustDistrictProduction::~AdjustDistrictProduction() {
    /* XP2 assembly
    0x2431960: push   rbx
    0x2431961: mov    rbx,rdi
    0x2431964: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431969: mov    rdi,rbx
    0x243196c: pop    rbx
    0x243196d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431960);
}

// XP2 pending 0x2483950
AdjustDistrictProduction::AdjustDistrictProduction() {
    /* XP2 assembly
    0x2483950: push   rbx
    0x2483951: mov    rbx,rdi
    0x2483954: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2483959: mov    rax,QWORD PTR [rip+0x169bd80]        # 3b1f6e0 <vtable for GameEffects::Effects::AdjustDistrictProduction+0xe2c38>
    0x2483960: add    rax,0x10
    0x2483964: mov    QWORD PTR [rbx],rax
    0x2483967: pop    rbx
    0x2483968: ret
    */
    xp2::unimplemented(0x2483950);
}

} // namespace xp2::GameEffects::Effects
