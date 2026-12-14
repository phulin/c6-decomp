#include "xp2/GameEffects/Effects/GovernorAdjustCityCopyLuxuriesForImport.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ad9d0
const char * GovernorAdjustCityCopyLuxuriesForImport::GetTypeName() {
    /* XP2 assembly
    0x23ad9d0: lea    rax,[rip+0xa65e2a]        # 2e13801 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d51>
    0x23ad9d7: ret
    */
    xp2::unimplemented(0x23ad9d0);
}

// XP2 pending 0x23ad9e0
void GovernorAdjustCityCopyLuxuriesForImport::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ad9e0: ret
    */
    xp2::unimplemented(0x23ad9e0);
}

// XP2 pending 0x2436c80
GovernorAdjustCityCopyLuxuriesForImport::~GovernorAdjustCityCopyLuxuriesForImport() {
    /* XP2 assembly
    0x2436c80: push   rbx
    0x2436c81: mov    rbx,rdi
    0x2436c84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436c89: mov    rdi,rbx
    0x2436c8c: pop    rbx
    0x2436c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436c80);
}

// XP2 pending 0x259f430
GovernorAdjustCityCopyLuxuriesForImport::GovernorAdjustCityCopyLuxuriesForImport() {
    /* XP2 assembly
    0x259f430: push   rbx
    0x259f431: mov    rbx,rdi
    0x259f434: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x259f439: mov    rax,QWORD PTR [rip+0x156fa40]        # 3b0ee80 <vtable for GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport+0xb9ec8>
    0x259f440: add    rax,0x10
    0x259f444: mov    QWORD PTR [rbx],rax
    0x259f447: pop    rbx
    0x259f448: ret
    */
    xp2::unimplemented(0x259f430);
}

} // namespace xp2::GameEffects::Effects
