#include "xp2/GameEffects/Effects/AdjustCityAmenitiesFromReligion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23461e0
const char * AdjustCityAmenitiesFromReligion::GetTypeName() {
    /* XP2 assembly
    0x23461e0: lea    rax,[rip+0xacbb62]        # 2e11d49 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x299>
    0x23461e7: ret
    */
    xp2::unimplemented(0x23461e0);
}

// XP2 pending 0x23461f0
void AdjustCityAmenitiesFromReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23461f0: ret
    */
    xp2::unimplemented(0x23461f0);
}

// XP2 pending 0x24311d0
AdjustCityAmenitiesFromReligion::~AdjustCityAmenitiesFromReligion() {
    /* XP2 assembly
    0x24311d0: push   rbx
    0x24311d1: mov    rbx,rdi
    0x24311d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24311d9: mov    rdi,rbx
    0x24311dc: pop    rbx
    0x24311dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24311d0);
}

// XP2 pending 0x2471740
AdjustCityAmenitiesFromReligion::AdjustCityAmenitiesFromReligion() {
    /* XP2 assembly
    0x2471740: push   rbx
    0x2471741: mov    rbx,rdi
    0x2471744: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2471749: mov    rax,QWORD PTR [rip+0x16a4390]        # 3b15ae0 <vtable for GameEffects::Effects::AdjustCityAmenitiesFromReligion+0xdb168>
    0x2471750: add    rax,0x10
    0x2471754: mov    QWORD PTR [rbx],rax
    0x2471757: pop    rbx
    0x2471758: ret
    */
    xp2::unimplemented(0x2471740);
}

} // namespace xp2::GameEffects::Effects
