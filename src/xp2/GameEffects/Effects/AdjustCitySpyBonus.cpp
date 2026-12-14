#include "xp2/GameEffects/Effects/AdjustCitySpyBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347b30
const char * AdjustCitySpyBonus::GetTypeName() {
    /* XP2 assembly
    0x2347b30: lea    rax,[rip+0xaca59e]        # 2e120d5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x625>
    0x2347b37: ret
    */
    xp2::unimplemented(0x2347b30);
}

// XP2 pending 0x2347b40
void AdjustCitySpyBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347b40: ret
    */
    xp2::unimplemented(0x2347b40);
}

// XP2 pending 0x24314a0
AdjustCitySpyBonus::~AdjustCitySpyBonus() {
    /* XP2 assembly
    0x24314a0: push   rbx
    0x24314a1: mov    rbx,rdi
    0x24314a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24314a9: mov    rdi,rbx
    0x24314ac: pop    rbx
    0x24314ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24314a0);
}

// XP2 pending 0x24789f0
AdjustCitySpyBonus::AdjustCitySpyBonus() {
    /* XP2 assembly
    0x24789f0: push   rbx
    0x24789f1: mov    rbx,rdi
    0x24789f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24789f9: mov    rax,QWORD PTR [rip+0x16a8ba0]        # 3b215a0 <vtable for GameEffects::Effects::AdjustCitySpyBonus+0xe5f08>
    0x2478a00: add    rax,0x10
    0x2478a04: mov    QWORD PTR [rbx],rax
    0x2478a07: pop    rbx
    0x2478a08: ret
    */
    xp2::unimplemented(0x24789f0);
}

} // namespace xp2::GameEffects::Effects
