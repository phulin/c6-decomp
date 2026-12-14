#include "xp2/GameEffects/Effects/AdjustCityTourism.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3c10
const char * AdjustCityTourism::GetTypeName() {
    /* XP2 assembly
    0x23a3c10: lea    rax,[rip+0xa6e4db]        # 2e120f2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x642>
    0x23a3c17: ret
    */
    xp2::unimplemented(0x23a3c10);
}

// XP2 pending 0x23a3c20
void AdjustCityTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3c20: ret
    */
    xp2::unimplemented(0x23a3c20);
}

// XP2 pending 0x2435c90
AdjustCityTourism::~AdjustCityTourism() {
    /* XP2 assembly
    0x2435c90: push   rbx
    0x2435c91: mov    rbx,rdi
    0x2435c94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c99: mov    rdi,rbx
    0x2435c9c: pop    rbx
    0x2435c9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435c90);
}

// XP2 pending 0x257edd0
AdjustCityTourism::AdjustCityTourism() {
    /* XP2 assembly
    0x257edd0: push   rbx
    0x257edd1: mov    rbx,rdi
    0x257edd4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x257edd9: mov    rax,QWORD PTR [rip+0x158ec90]        # 3b0da70 <vtable for GameEffects::Effects::AdjustCityTourism+0xbc778>
    0x257ede0: add    rax,0x10
    0x257ede4: mov    QWORD PTR [rbx],rax
    0x257ede7: pop    rbx
    0x257ede8: ret
    */
    xp2::unimplemented(0x257edd0);
}

} // namespace xp2::GameEffects::Effects
