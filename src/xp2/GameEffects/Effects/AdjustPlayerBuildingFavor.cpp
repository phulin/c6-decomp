#include "xp2/GameEffects/Effects/AdjustPlayerBuildingFavor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3010
const char * AdjustPlayerBuildingFavor::GetTypeName() {
    /* XP2 assembly
    0x23d3010: lea    rax,[rip+0xa3f8a0]        # 2e128b7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe07>
    0x23d3017: ret
    */
    xp2::unimplemented(0x23d3010);
}

// XP2 pending 0x23d3020
void AdjustPlayerBuildingFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3020: ret
    */
    xp2::unimplemented(0x23d3020);
}

// XP2 pending 0x2437d40
AdjustPlayerBuildingFavor::~AdjustPlayerBuildingFavor() {
    /* XP2 assembly
    0x2437d40: push   rbx
    0x2437d41: mov    rbx,rdi
    0x2437d44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437d49: mov    rdi,rbx
    0x2437d4c: pop    rbx
    0x2437d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437d40);
}

// XP2 pending 0x25fd470
AdjustPlayerBuildingFavor::AdjustPlayerBuildingFavor() {
    /* XP2 assembly
    0x25fd470: push   rbx
    0x25fd471: mov    rbx,rdi
    0x25fd474: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fd479: mov    rax,QWORD PTR [rip+0x151eac0]        # 3b1bf40 <vtable for GameEffects::Effects::AdjustPlayerBuildingFavor+0xc11d8>
    0x25fd480: add    rax,0x10
    0x25fd484: mov    QWORD PTR [rbx],rax
    0x25fd487: pop    rbx
    0x25fd488: ret
    */
    xp2::unimplemented(0x25fd470);
}

} // namespace xp2::GameEffects::Effects
