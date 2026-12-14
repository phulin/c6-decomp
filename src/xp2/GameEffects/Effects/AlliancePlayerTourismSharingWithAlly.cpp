#include "xp2/GameEffects/Effects/AlliancePlayerTourismSharingWithAlly.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aa910
const char * AlliancePlayerTourismSharingWithAlly::GetTypeName() {
    /* XP2 assembly
    0x23aa910: lea    rax,[rip+0xa68d55]        # 2e1366c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bbc>
    0x23aa917: ret
    */
    xp2::unimplemented(0x23aa910);
}

// XP2 pending 0x23aa920
void AlliancePlayerTourismSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa920: ret
    */
    xp2::unimplemented(0x23aa920);
}

// XP2 pending 0x2436890
// XP2 pending 0x24368c0
AlliancePlayerTourismSharingWithAlly::~AlliancePlayerTourismSharingWithAlly() {
    /* XP2 assembly
    0x2436890: push   rbx
    0x2436891: mov    rbx,rdi
    0x2436894: mov    rax,QWORD PTR [rip+0x16e38e5]        # 3b1a180 <vtable for GameEffects::Effects::AlliancePlayerTourismSharingWithAlly+0xc5c88>
    0x243689b: add    rax,0x10
    0x243689f: mov    QWORD PTR [rbx],rax
    0x24368a2: lea    rdi,[rbx+0x8]
    0x24368a6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24368ab: mov    rdi,rbx
    0x24368ae: pop    rbx
    0x24368af: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24368c0: push   rbx
    0x24368c1: mov    rbx,rdi
    0x24368c4: call   1e4b2f0 <GameEffects::Effects::AlliancePlayerTourismSharingWithAlly::~AlliancePlayerTourismSharingWithAlly()@plt>
    0x24368c9: mov    rdi,rbx
    0x24368cc: pop    rbx
    0x24368cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436890);
}

// XP2 pending 0x2599970
AlliancePlayerTourismSharingWithAlly::AlliancePlayerTourismSharingWithAlly() {
    /* XP2 assembly
    0x2599970: push   rbx
    0x2599971: mov    rbx,rdi
    0x2599974: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2599979: mov    rax,QWORD PTR [rip+0x1580800]        # 3b1a180 <vtable for GameEffects::Effects::AlliancePlayerTourismSharingWithAlly+0xc5c88>
    0x2599980: add    rax,0x10
    0x2599984: mov    QWORD PTR [rbx],rax
    0x2599987: xorps  xmm0,xmm0
    0x259998a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259998e: pop    rbx
    0x259998f: ret
    */
    xp2::unimplemented(0x2599970);
}

} // namespace xp2::GameEffects::Effects
