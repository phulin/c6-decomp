#include "xp2/GameEffects/Effects/AllianceGrantSharedVis.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aa050
const char * AllianceGrantSharedVis::GetTypeName() {
    /* XP2 assembly
    0x23aa050: lea    rax,[rip+0xaf4f7f]        # 2e9efd6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98a6>
    0x23aa057: ret
    */
    xp2::unimplemented(0x23aa050);
}

// XP2 pending 0x23aa060
void AllianceGrantSharedVis::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa060: ret
    */
    xp2::unimplemented(0x23aa060);
}

// XP2 pending 0x24366b0
// XP2 pending 0x24366e0
AllianceGrantSharedVis::~AllianceGrantSharedVis() {
    /* XP2 assembly
    0x24366b0: push   rbx
    0x24366b1: mov    rbx,rdi
    0x24366b4: mov    rax,QWORD PTR [rip+0x16d1d25]        # 3b083e0 <vtable for GameEffects::Effects::AllianceGrantSharedVis+0xb42a8>
    0x24366bb: add    rax,0x10
    0x24366bf: mov    QWORD PTR [rbx],rax
    0x24366c2: lea    rdi,[rbx+0x8]
    0x24366c6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24366cb: mov    rdi,rbx
    0x24366ce: pop    rbx
    0x24366cf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24366e0: push   rbx
    0x24366e1: mov    rbx,rdi
    0x24366e4: call   1e99de0 <GameEffects::Effects::AllianceGrantSharedVis::~AllianceGrantSharedVis()@plt>
    0x24366e9: mov    rdi,rbx
    0x24366ec: pop    rbx
    0x24366ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24366b0);
}

// XP2 pending 0x2597910
AllianceGrantSharedVis::AllianceGrantSharedVis() {
    /* XP2 assembly
    0x2597910: push   rbx
    0x2597911: mov    rbx,rdi
    0x2597914: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2597919: mov    rax,QWORD PTR [rip+0x1570ac0]        # 3b083e0 <vtable for GameEffects::Effects::AllianceGrantSharedVis+0xb42a8>
    0x2597920: add    rax,0x10
    0x2597924: mov    QWORD PTR [rbx],rax
    0x2597927: xorps  xmm0,xmm0
    0x259792a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259792e: pop    rbx
    0x259792f: ret
    */
    xp2::unimplemented(0x2597910);
}

} // namespace xp2::GameEffects::Effects
