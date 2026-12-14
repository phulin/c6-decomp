#include "xp2/GameEffects/Effects/AddFavor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cc7e0
const char * AddFavor::GetTypeName() {
    /* XP2 assembly
    0x23cc7e0: lea    rax,[rip+0xa4614e]        # 2e12935 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe85>
    0x23cc7e7: ret
    */
    xp2::unimplemented(0x23cc7e0);
}

// XP2 pending 0x23cc7f0
void AddFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cc7f0: ret
    */
    xp2::unimplemented(0x23cc7f0);
}

// XP2 pending 0x2437270
// XP2 pending 0x24372a0
AddFavor::~AddFavor() {
    /* XP2 assembly
    0x2437270: push   rbx
    0x2437271: mov    rbx,rdi
    0x2437274: mov    rax,QWORD PTR [rip+0x16cf4b5]        # 3b06730 <vtable for GameEffects::Effects::AddFavor+0xaecc8>
    0x243727b: add    rax,0x10
    0x243727f: mov    QWORD PTR [rbx],rax
    0x2437282: lea    rdi,[rbx+0x10]
    0x2437286: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243728b: mov    rdi,rbx
    0x243728e: pop    rbx
    0x243728f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24372a0: push   rbx
    0x24372a1: mov    rbx,rdi
    0x24372a4: call   1f9f120 <GameEffects::Effects::AddFavor::~AddFavor()@plt>
    0x24372a9: mov    rdi,rbx
    0x24372ac: pop    rbx
    0x24372ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437270);
}

// XP2 pending 0x25e1900
AddFavor::AddFavor() {
    /* XP2 assembly
    0x25e1900: push   rbx
    0x25e1901: mov    rbx,rdi
    0x25e1904: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e1909: mov    rax,QWORD PTR [rip+0x1524e20]        # 3b06730 <vtable for GameEffects::Effects::AddFavor+0xaecc8>
    0x25e1910: add    rax,0x10
    0x25e1914: mov    QWORD PTR [rbx],rax
    0x25e1917: xorps  xmm0,xmm0
    0x25e191a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25e191e: pop    rbx
    0x25e191f: ret
    */
    xp2::unimplemented(0x25e1900);
}

} // namespace xp2::GameEffects::Effects
