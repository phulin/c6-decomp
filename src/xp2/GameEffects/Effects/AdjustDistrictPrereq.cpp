#include "xp2/GameEffects/Effects/AdjustDistrictPrereq.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d0050
const char * AdjustDistrictPrereq::GetTypeName() {
    /* XP2 assembly
    0x23d0050: lea    rax,[rip+0xad25ea]        # 2ea2641 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf11>
    0x23d0057: ret
    */
    xp2::unimplemented(0x23d0050);
}

// XP2 pending 0x23d0060
void AdjustDistrictPrereq::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d0060: ret
    */
    xp2::unimplemented(0x23d0060);
}

// XP2 pending 0x24378b0
AdjustDistrictPrereq::~AdjustDistrictPrereq() {
    /* XP2 assembly
    0x24378b0: push   rbx
    0x24378b1: mov    rbx,rdi
    0x24378b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24378b9: mov    rdi,rbx
    0x24378bc: pop    rbx
    0x24378bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24378b0);
}

// XP2 pending 0x25f1580
AdjustDistrictPrereq::AdjustDistrictPrereq() {
    /* XP2 assembly
    0x25f1580: push   rbx
    0x25f1581: mov    rbx,rdi
    0x25f1584: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f1589: mov    rax,QWORD PTR [rip+0x1526160]        # 3b176f0 <vtable for GameEffects::Effects::AdjustDistrictPrereq+0xbdf68>
    0x25f1590: add    rax,0x10
    0x25f1594: mov    QWORD PTR [rbx],rax
    0x25f1597: pop    rbx
    0x25f1598: ret
    */
    xp2::unimplemented(0x25f1580);
}

} // namespace xp2::GameEffects::Effects
