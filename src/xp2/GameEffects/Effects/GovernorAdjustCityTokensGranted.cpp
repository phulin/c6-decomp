#include "xp2/GameEffects/Effects/GovernorAdjustCityTokensGranted.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23adae0
const char * GovernorAdjustCityTokensGranted::GetTypeName() {
    /* XP2 assembly
    0x23adae0: lea    rax,[rip+0xa65d86]        # 2e1386d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1dbd>
    0x23adae7: ret
    */
    xp2::unimplemented(0x23adae0);
}

// XP2 pending 0x23adaf0
void GovernorAdjustCityTokensGranted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23adaf0: ret
    */
    xp2::unimplemented(0x23adaf0);
}

// XP2 pending 0x2436ca0
GovernorAdjustCityTokensGranted::~GovernorAdjustCityTokensGranted() {
    /* XP2 assembly
    0x2436ca0: push   rbx
    0x2436ca1: mov    rbx,rdi
    0x2436ca4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436ca9: mov    rdi,rbx
    0x2436cac: pop    rbx
    0x2436cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436ca0);
}

// XP2 pending 0x259f990
GovernorAdjustCityTokensGranted::GovernorAdjustCityTokensGranted() {
    /* XP2 assembly
    0x259f990: push   rbx
    0x259f991: mov    rbx,rdi
    0x259f994: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x259f999: mov    rax,QWORD PTR [rip+0x157c1d0]        # 3b1bb70 <vtable for GameEffects::Effects::GovernorAdjustCityTokensGranted+0xc6b18>
    0x259f9a0: add    rax,0x10
    0x259f9a4: mov    QWORD PTR [rbx],rax
    0x259f9a7: pop    rbx
    0x259f9a8: ret
    */
    xp2::unimplemented(0x259f990);
}

} // namespace xp2::GameEffects::Effects
