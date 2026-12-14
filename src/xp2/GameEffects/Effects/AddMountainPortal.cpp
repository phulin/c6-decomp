#include "xp2/GameEffects/Effects/AddMountainPortal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cc990
const char * AddMountainPortal::GetTypeName() {
    /* XP2 assembly
    0x23cc990: lea    rax,[rip+0xa471b5]        # 2e13b4c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x209c>
    0x23cc997: ret
    */
    xp2::unimplemented(0x23cc990);
}

// XP2 pending 0x23cc9a0
void AddMountainPortal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cc9a0: ret
    */
    xp2::unimplemented(0x23cc9a0);
}

// XP2 pending 0x24372c0
AddMountainPortal::~AddMountainPortal() {
    /* XP2 assembly
    0x24372c0: push   rbx
    0x24372c1: mov    rbx,rdi
    0x24372c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24372c9: mov    rdi,rbx
    0x24372cc: pop    rbx
    0x24372cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24372c0);
}

// XP2 pending 0x25e1e40
AddMountainPortal::AddMountainPortal() {
    /* XP2 assembly
    0x25e1e40: push   rbx
    0x25e1e41: mov    rbx,rdi
    0x25e1e44: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25e1e49: mov    rax,QWORD PTR [rip+0x152f448]        # 3b11298 <vtable for GameEffects::Effects::AddMountainPortal+0xb9790>
    0x25e1e50: add    rax,0x10
    0x25e1e54: mov    QWORD PTR [rbx],rax
    0x25e1e57: pop    rbx
    0x25e1e58: ret
    */
    xp2::unimplemented(0x25e1e40);
}

} // namespace xp2::GameEffects::Effects
