#include "xp2/GameEffects/Effects/AdjustBuildingYieldModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2345690
const char * AdjustBuildingYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x2345690: lea    rax,[rip+0xacc5dd]        # 2e11c74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c4>
    0x2345697: ret
    */
    xp2::unimplemented(0x2345690);
}

// XP2 pending 0x23456a0
void AdjustBuildingYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23456a0: ret
    */
    xp2::unimplemented(0x23456a0);
}

// XP2 pending 0x24310e0
AdjustBuildingYieldModifier::~AdjustBuildingYieldModifier() {
    /* XP2 assembly
    0x24310e0: push   rbx
    0x24310e1: mov    rbx,rdi
    0x24310e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24310e9: mov    rdi,rbx
    0x24310ec: pop    rbx
    0x24310ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24310e0);
}

// XP2 pending 0x246f6e0
AdjustBuildingYieldModifier::AdjustBuildingYieldModifier() {
    /* XP2 assembly
    0x246f6e0: push   rbx
    0x246f6e1: mov    rbx,rdi
    0x246f6e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246f6e9: mov    rax,QWORD PTR [rip+0x16995f8]        # 3b08ce8 <vtable for GameEffects::Effects::AdjustBuildingYieldModifier+0xce730>
    0x246f6f0: add    rax,0x10
    0x246f6f4: mov    QWORD PTR [rbx],rax
    0x246f6f7: pop    rbx
    0x246f6f8: ret
    */
    xp2::unimplemented(0x246f6e0);
}

} // namespace xp2::GameEffects::Effects
