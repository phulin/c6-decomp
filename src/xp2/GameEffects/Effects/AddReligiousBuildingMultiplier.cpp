#include "xp2/GameEffects/Effects/AddReligiousBuildingMultiplier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344490
const char * AddReligiousBuildingMultiplier::GetTypeName() {
    /* XP2 assembly
    0x2344490: lea    rax,[rip+0xacd735]        # 2e11bcc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c>
    0x2344497: ret
    */
    xp2::unimplemented(0x2344490);
}

// XP2 pending 0x23444a0
void AddReligiousBuildingMultiplier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23444a0: ret
    */
    xp2::unimplemented(0x23444a0);
}

// XP2 pending 0x2430f30
AddReligiousBuildingMultiplier::~AddReligiousBuildingMultiplier() {
    /* XP2 assembly
    0x2430f30: push   rbx
    0x2430f31: mov    rbx,rdi
    0x2430f34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430f39: mov    rdi,rbx
    0x2430f3c: pop    rbx
    0x2430f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430f30);
}

// XP2 pending 0x246b590
AddReligiousBuildingMultiplier::AddReligiousBuildingMultiplier() {
    /* XP2 assembly
    0x246b590: push   rbx
    0x246b591: mov    rbx,rdi
    0x246b594: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246b599: mov    rax,QWORD PTR [rip+0x169d790]        # 3b08d30 <vtable for GameEffects::Effects::AddReligiousBuildingMultiplier+0xcef18>
    0x246b5a0: add    rax,0x10
    0x246b5a4: mov    QWORD PTR [rbx],rax
    0x246b5a7: pop    rbx
    0x246b5a8: ret
    */
    xp2::unimplemented(0x246b590);
}

} // namespace xp2::GameEffects::Effects
