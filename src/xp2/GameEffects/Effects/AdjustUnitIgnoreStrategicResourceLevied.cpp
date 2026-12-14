#include "xp2/GameEffects/Effects/AdjustUnitIgnoreStrategicResourceLevied.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d8010
const char * AdjustUnitIgnoreStrategicResourceLevied::GetTypeName() {
    /* XP2 assembly
    0x23d8010: lea    rax,[rip+0xacbd3e]        # 2ea3d55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe625>
    0x23d8017: ret
    */
    xp2::unimplemented(0x23d8010);
}

// XP2 pending 0x23d8020
void AdjustUnitIgnoreStrategicResourceLevied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8020: ret
    */
    xp2::unimplemented(0x23d8020);
}

// XP2 pending 0x24385d0
AdjustUnitIgnoreStrategicResourceLevied::~AdjustUnitIgnoreStrategicResourceLevied() {
    /* XP2 assembly
    0x24385d0: push   rbx
    0x24385d1: mov    rbx,rdi
    0x24385d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24385d9: mov    rdi,rbx
    0x24385dc: pop    rbx
    0x24385dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24385d0);
}

// XP2 pending 0x26138a0
AdjustUnitIgnoreStrategicResourceLevied::AdjustUnitIgnoreStrategicResourceLevied() {
    /* XP2 assembly
    0x26138a0: push   rbx
    0x26138a1: mov    rbx,rdi
    0x26138a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26138a9: mov    rax,QWORD PTR [rip+0x14f5a30]        # 3b092e0 <vtable for GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied+0xabc18>
    0x26138b0: add    rax,0x10
    0x26138b4: mov    QWORD PTR [rbx],rax
    0x26138b7: pop    rbx
    0x26138b8: ret
    */
    xp2::unimplemented(0x26138a0);
}

} // namespace xp2::GameEffects::Effects
