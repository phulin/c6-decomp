#include "xp2/GameEffects/Effects/AdjustCityPreventBypassOuterDefenses.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf200
const char * AdjustCityPreventBypassOuterDefenses::GetTypeName() {
    /* XP2 assembly
    0x23cf200: lea    rax,[rip+0xad3142]        # 2ea2349 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc19>
    0x23cf207: ret
    */
    xp2::unimplemented(0x23cf200);
}

// XP2 pending 0x23cf210
void AdjustCityPreventBypassOuterDefenses::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf210: ret
    */
    xp2::unimplemented(0x23cf210);
}

// XP2 pending 0x24376f0
AdjustCityPreventBypassOuterDefenses::~AdjustCityPreventBypassOuterDefenses() {
    /* XP2 assembly
    0x24376f0: push   rbx
    0x24376f1: mov    rbx,rdi
    0x24376f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24376f9: mov    rdi,rbx
    0x24376fc: pop    rbx
    0x24376fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24376f0);
}

// XP2 pending 0x25eca60
AdjustCityPreventBypassOuterDefenses::AdjustCityPreventBypassOuterDefenses() {
    /* XP2 assembly
    0x25eca60: push   rbx
    0x25eca61: mov    rbx,rdi
    0x25eca64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eca69: mov    rax,QWORD PTR [rip+0x1532500]        # 3b1ef70 <vtable for GameEffects::Effects::AdjustCityPreventBypassOuterDefenses+0xc6098>
    0x25eca70: add    rax,0x10
    0x25eca74: mov    QWORD PTR [rbx],rax
    0x25eca77: pop    rbx
    0x25eca78: ret
    */
    xp2::unimplemented(0x25eca60);
}

} // namespace xp2::GameEffects::Effects
