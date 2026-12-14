#include "xp2/GameEffects/Effects/AlliancePlayerReligiousPressure.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aa4b0
const char * AlliancePlayerReligiousPressure::GetTypeName() {
    /* XP2 assembly
    0x23aa4b0: lea    rax,[rip+0xaf4b60]        # 2e9f017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98e7>
    0x23aa4b7: ret
    */
    xp2::unimplemented(0x23aa4b0);
}

// XP2 pending 0x23aa4c0
void AlliancePlayerReligiousPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa4c0: ret
    */
    xp2::unimplemented(0x23aa4c0);
}

// XP2 pending 0x24367a0
// XP2 pending 0x24367d0
AlliancePlayerReligiousPressure::~AlliancePlayerReligiousPressure() {
    /* XP2 assembly
    0x24367a0: push   rbx
    0x24367a1: mov    rbx,rdi
    0x24367a4: mov    rax,QWORD PTR [rip+0x16dd585]        # 3b13d30 <vtable for GameEffects::Effects::AlliancePlayerReligiousPressure+0xbfa18>
    0x24367ab: add    rax,0x10
    0x24367af: mov    QWORD PTR [rbx],rax
    0x24367b2: lea    rdi,[rbx+0x8]
    0x24367b6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24367bb: mov    rdi,rbx
    0x24367be: pop    rbx
    0x24367bf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24367d0: push   rbx
    0x24367d1: mov    rbx,rdi
    0x24367d4: call   1f19ad0 <GameEffects::Effects::AlliancePlayerReligiousPressure::~AlliancePlayerReligiousPressure()@plt>
    0x24367d9: mov    rdi,rbx
    0x24367dc: pop    rbx
    0x24367dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24367a0);
}

// XP2 pending 0x2598950
AlliancePlayerReligiousPressure::AlliancePlayerReligiousPressure() {
    /* XP2 assembly
    0x2598950: push   rbx
    0x2598951: mov    rbx,rdi
    0x2598954: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2598959: mov    rax,QWORD PTR [rip+0x157b3d0]        # 3b13d30 <vtable for GameEffects::Effects::AlliancePlayerReligiousPressure+0xbfa18>
    0x2598960: add    rax,0x10
    0x2598964: mov    QWORD PTR [rbx],rax
    0x2598967: xorps  xmm0,xmm0
    0x259896a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259896e: pop    rbx
    0x259896f: ret
    */
    xp2::unimplemented(0x2598950);
}

} // namespace xp2::GameEffects::Effects
