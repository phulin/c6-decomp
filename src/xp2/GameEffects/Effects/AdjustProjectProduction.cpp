#include "xp2/GameEffects/Effects/AdjustProjectProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a84d0
const char * AdjustProjectProduction::GetTypeName() {
    /* XP2 assembly
    0x23a84d0: lea    rax,[rip+0xa6a978]        # 2e12e4f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x139f>
    0x23a84d7: ret
    */
    xp2::unimplemented(0x23a84d0);
}

// XP2 pending 0x23a84e0
void AdjustProjectProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a84e0: ret
    */
    xp2::unimplemented(0x23a84e0);
}

// XP2 pending 0x24363d0
AdjustProjectProduction::~AdjustProjectProduction() {
    /* XP2 assembly
    0x24363d0: push   rbx
    0x24363d1: mov    rbx,rdi
    0x24363d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24363d9: mov    rdi,rbx
    0x24363dc: pop    rbx
    0x24363dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24363d0);
}

// XP2 pending 0x2591750
AdjustProjectProduction::AdjustProjectProduction() {
    /* XP2 assembly
    0x2591750: push   rbx
    0x2591751: mov    rbx,rdi
    0x2591754: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2591759: mov    rax,QWORD PTR [rip+0x1576ca0]        # 3b08400 <vtable for GameEffects::Effects::AdjustProjectProduction+0xb4ea8>
    0x2591760: add    rax,0x10
    0x2591764: mov    QWORD PTR [rbx],rax
    0x2591767: pop    rbx
    0x2591768: ret
    */
    xp2::unimplemented(0x2591750);
}

} // namespace xp2::GameEffects::Effects
