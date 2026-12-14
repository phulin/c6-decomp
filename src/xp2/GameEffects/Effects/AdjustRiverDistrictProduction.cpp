#include "xp2/GameEffects/Effects/AdjustRiverDistrictProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2353ec0
const char * AdjustRiverDistrictProduction::GetTypeName() {
    /* XP2 assembly
    0x2353ec0: lea    rax,[rip+0xabf064]        # 2e12f2b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x147b>
    0x2353ec7: ret
    */
    xp2::unimplemented(0x2353ec0);
}

// XP2 pending 0x2353ed0
void AdjustRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353ed0: ret
    */
    xp2::unimplemented(0x2353ed0);
}

// XP2 pending 0x2432960
AdjustRiverDistrictProduction::~AdjustRiverDistrictProduction() {
    /* XP2 assembly
    0x2432960: push   rbx
    0x2432961: mov    rbx,rdi
    0x2432964: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432969: mov    rdi,rbx
    0x243296c: pop    rbx
    0x243296d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432960);
}

// XP2 pending 0x24aaf20
AdjustRiverDistrictProduction::AdjustRiverDistrictProduction() {
    /* XP2 assembly
    0x24aaf20: push   rbx
    0x24aaf21: mov    rbx,rdi
    0x24aaf24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24aaf29: mov    rax,QWORD PTR [rip+0x1667368]        # 3b12298 <vtable for GameEffects::Effects::AdjustRiverDistrictProduction+0xd1050>
    0x24aaf30: add    rax,0x10
    0x24aaf34: mov    QWORD PTR [rbx],rax
    0x24aaf37: pop    rbx
    0x24aaf38: ret
    */
    xp2::unimplemented(0x24aaf20);
}

} // namespace xp2::GameEffects::Effects
