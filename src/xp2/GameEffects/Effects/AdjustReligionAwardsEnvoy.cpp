#include "xp2/GameEffects/Effects/AdjustReligionAwardsEnvoy.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23536a0
const char * AdjustReligionAwardsEnvoy::GetTypeName() {
    /* XP2 assembly
    0x23536a0: lea    rax,[rip+0xb450ce]        # 2e98775 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3045>
    0x23536a7: ret
    */
    xp2::unimplemented(0x23536a0);
}

// XP2 pending 0x23536b0
void AdjustReligionAwardsEnvoy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23536b0: ret
    */
    xp2::unimplemented(0x23536b0);
}

// XP2 pending 0x2432880
AdjustReligionAwardsEnvoy::~AdjustReligionAwardsEnvoy() {
    /* XP2 assembly
    0x2432880: push   rbx
    0x2432881: mov    rbx,rdi
    0x2432884: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432889: mov    rdi,rbx
    0x243288c: pop    rbx
    0x243288d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432880);
}

// XP2 pending 0x24a8980
AdjustReligionAwardsEnvoy::AdjustReligionAwardsEnvoy() {
    /* XP2 assembly
    0x24a8980: push   rbx
    0x24a8981: mov    rbx,rdi
    0x24a8984: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24a8989: mov    rax,QWORD PTR [rip+0x1667230]        # 3b0fbc0 <vtable for GameEffects::Effects::AdjustReligionAwardsEnvoy+0xcedd8>
    0x24a8990: add    rax,0x10
    0x24a8994: mov    QWORD PTR [rbx],rax
    0x24a8997: pop    rbx
    0x24a8998: ret
    */
    xp2::unimplemented(0x24a8980);
}

} // namespace xp2::GameEffects::Effects
