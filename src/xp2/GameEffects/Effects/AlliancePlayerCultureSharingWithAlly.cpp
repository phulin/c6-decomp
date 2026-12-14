#include "xp2/GameEffects/Effects/AlliancePlayerCultureSharingWithAlly.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aa1d0
const char * AlliancePlayerCultureSharingWithAlly::GetTypeName() {
    /* XP2 assembly
    0x23aa1d0: lea    rax,[rip+0xaf4e20]        # 2e9eff7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98c7>
    0x23aa1d7: ret
    */
    xp2::unimplemented(0x23aa1d0);
}

// XP2 pending 0x23aa1e0
void AlliancePlayerCultureSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa1e0: ret
    */
    xp2::unimplemented(0x23aa1e0);
}

// XP2 pending 0x2436700
// XP2 pending 0x2436730
AlliancePlayerCultureSharingWithAlly::~AlliancePlayerCultureSharingWithAlly() {
    /* XP2 assembly
    0x2436700: push   rbx
    0x2436701: mov    rbx,rdi
    0x2436704: mov    rax,QWORD PTR [rip+0x16d8dfd]        # 3b0f508 <vtable for GameEffects::Effects::AlliancePlayerCultureSharingWithAlly+0xbb330>
    0x243670b: add    rax,0x10
    0x243670f: mov    QWORD PTR [rbx],rax
    0x2436712: lea    rdi,[rbx+0x8]
    0x2436716: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243671b: mov    rdi,rbx
    0x243671e: pop    rbx
    0x243671f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436730: push   rbx
    0x2436731: mov    rbx,rdi
    0x2436734: call   1f40f40 <GameEffects::Effects::AlliancePlayerCultureSharingWithAlly::~AlliancePlayerCultureSharingWithAlly()@plt>
    0x2436739: mov    rdi,rbx
    0x243673c: pop    rbx
    0x243673d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436700);
}

// XP2 pending 0x2597e90
AlliancePlayerCultureSharingWithAlly::AlliancePlayerCultureSharingWithAlly() {
    /* XP2 assembly
    0x2597e90: push   rbx
    0x2597e91: mov    rbx,rdi
    0x2597e94: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2597e99: mov    rax,QWORD PTR [rip+0x1577668]        # 3b0f508 <vtable for GameEffects::Effects::AlliancePlayerCultureSharingWithAlly+0xbb330>
    0x2597ea0: add    rax,0x10
    0x2597ea4: mov    QWORD PTR [rbx],rax
    0x2597ea7: xorps  xmm0,xmm0
    0x2597eaa: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2597eae: pop    rbx
    0x2597eaf: ret
    */
    xp2::unimplemented(0x2597e90);
}

} // namespace xp2::GameEffects::Effects
