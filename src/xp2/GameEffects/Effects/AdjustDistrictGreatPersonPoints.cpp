#include "xp2/GameEffects/Effects/AdjustDistrictGreatPersonPoints.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a4a10
const char * AdjustDistrictGreatPersonPoints::GetTypeName() {
    /* XP2 assembly
    0x23a4a10: lea    rax,[rip+0xa6d95f]        # 2e12376 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8c6>
    0x23a4a17: ret
    */
    xp2::unimplemented(0x23a4a10);
}

// XP2 pending 0x23a4a20
void AdjustDistrictGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4a20: ret
    */
    xp2::unimplemented(0x23a4a20);
}

// XP2 pending 0x2435de0
AdjustDistrictGreatPersonPoints::~AdjustDistrictGreatPersonPoints() {
    /* XP2 assembly
    0x2435de0: push   rbx
    0x2435de1: mov    rbx,rdi
    0x2435de4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435de9: mov    rdi,rbx
    0x2435dec: pop    rbx
    0x2435ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435de0);
}

// XP2 pending 0x2581ed0
AdjustDistrictGreatPersonPoints::AdjustDistrictGreatPersonPoints() {
    /* XP2 assembly
    0x2581ed0: push   rbx
    0x2581ed1: mov    rbx,rdi
    0x2581ed4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2581ed9: mov    rax,QWORD PTR [rip+0x1585fe0]        # 3b07ec0 <vtable for GameEffects::Effects::AdjustDistrictGreatPersonPoints+0xb6648>
    0x2581ee0: add    rax,0x10
    0x2581ee4: mov    QWORD PTR [rbx],rax
    0x2581ee7: add    rbx,0x8
    0x2581eeb: mov    rdi,rbx
    0x2581eee: pop    rbx
    0x2581eef: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2581ed0);
}

} // namespace xp2::GameEffects::Effects
