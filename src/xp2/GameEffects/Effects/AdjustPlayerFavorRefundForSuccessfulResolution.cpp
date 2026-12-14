#include "xp2/GameEffects/Effects/AdjustPlayerFavorRefundForSuccessfulResolution.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3820
const char * AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeName() {
    /* XP2 assembly
    0x23d3820: lea    rax,[rip+0xacf905]        # 2ea312c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd9fc>
    0x23d3827: ret
    */
    xp2::unimplemented(0x23d3820);
}

// XP2 pending 0x23d3830
void AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3830: ret
    */
    xp2::unimplemented(0x23d3830);
}

// XP2 pending 0x2437e20
AdjustPlayerFavorRefundForSuccessfulResolution::~AdjustPlayerFavorRefundForSuccessfulResolution() {
    /* XP2 assembly
    0x2437e20: push   rbx
    0x2437e21: mov    rbx,rdi
    0x2437e24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437e29: mov    rdi,rbx
    0x2437e2c: pop    rbx
    0x2437e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437e20);
}

// XP2 pending 0x25ff570
AdjustPlayerFavorRefundForSuccessfulResolution::AdjustPlayerFavorRefundForSuccessfulResolution() {
    /* XP2 assembly
    0x25ff570: push   rbx
    0x25ff571: mov    rbx,rdi
    0x25ff574: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25ff579: mov    rax,QWORD PTR [rip+0x150f440]        # 3b0e9c0 <vtable for GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution+0xb3878>
    0x25ff580: add    rax,0x10
    0x25ff584: mov    QWORD PTR [rbx],rax
    0x25ff587: pop    rbx
    0x25ff588: ret
    */
    xp2::unimplemented(0x25ff570);
}

} // namespace xp2::GameEffects::Effects
