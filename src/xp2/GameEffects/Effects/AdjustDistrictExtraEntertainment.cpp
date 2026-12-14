#include "xp2/GameEffects/Effects/AdjustDistrictExtraEntertainment.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234a3c0
const char * AdjustDistrictExtraEntertainment::GetTypeName() {
    /* XP2 assembly
    0x234a3c0: lea    rax,[rip+0xb4d503]        # 2e978ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x219a>
    0x234a3c7: ret
    */
    xp2::unimplemented(0x234a3c0);
}

// XP2 pending 0x234a3d0
void AdjustDistrictExtraEntertainment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a3d0: ret
    */
    xp2::unimplemented(0x234a3d0);
}

// XP2 pending 0x24318c0
AdjustDistrictExtraEntertainment::~AdjustDistrictExtraEntertainment() {
    /* XP2 assembly
    0x24318c0: push   rbx
    0x24318c1: mov    rbx,rdi
    0x24318c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24318c9: mov    rdi,rbx
    0x24318cc: pop    rbx
    0x24318cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24318c0);
}

// XP2 pending 0x2481e70
AdjustDistrictExtraEntertainment::AdjustDistrictExtraEntertainment() {
    /* XP2 assembly
    0x2481e70: push   rbx
    0x2481e71: mov    rbx,rdi
    0x2481e74: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2481e79: mov    rax,QWORD PTR [rip+0x169a5d0]        # 3b1c450 <vtable for GameEffects::Effects::AdjustDistrictExtraEntertainment+0xdfcc8>
    0x2481e80: add    rax,0x10
    0x2481e84: mov    QWORD PTR [rbx],rax
    0x2481e87: pop    rbx
    0x2481e88: ret
    */
    xp2::unimplemented(0x2481e70);
}

} // namespace xp2::GameEffects::Effects
