#include "xp2/GameEffects/Effects/EnableUnitFaithPurchase.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23696b0
const char * EnableUnitFaithPurchase::GetTypeName() {
    /* XP2 assembly
    0x23696b0: lea    rax,[rip+0xaaa0f5]        # 2e137ac <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cfc>
    0x23696b7: ret
    */
    xp2::unimplemented(0x23696b0);
}

// XP2 pending 0x23696c0
void EnableUnitFaithPurchase::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23696c0: ret
    */
    xp2::unimplemented(0x23696c0);
}

// XP2 pending 0x24342b0
// XP2 pending 0x24342e0
EnableUnitFaithPurchase::~EnableUnitFaithPurchase() {
    /* XP2 assembly
    0x24342b0: push   rbx
    0x24342b1: mov    rbx,rdi
    0x24342b4: mov    rax,QWORD PTR [rip+0x16d3015]        # 3b072d0 <vtable for GameEffects::Effects::EnableUnitFaithPurchase+0xbf9a8>
    0x24342bb: add    rax,0x10
    0x24342bf: mov    QWORD PTR [rbx],rax
    0x24342c2: lea    rdi,[rbx+0x8]
    0x24342c6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24342cb: mov    rdi,rbx
    0x24342ce: pop    rbx
    0x24342cf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24342e0: push   rbx
    0x24342e1: mov    rbx,rdi
    0x24342e4: call   1f7e0e0 <GameEffects::Effects::EnableUnitFaithPurchase::~EnableUnitFaithPurchase()@plt>
    0x24342e9: mov    rdi,rbx
    0x24342ec: pop    rbx
    0x24342ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24342b0);
}

// XP2 pending 0x24e0ef0
EnableUnitFaithPurchase::EnableUnitFaithPurchase() {
    /* XP2 assembly
    0x24e0ef0: push   rbx
    0x24e0ef1: mov    rbx,rdi
    0x24e0ef4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e0ef9: mov    rax,QWORD PTR [rip+0x16263d0]        # 3b072d0 <vtable for GameEffects::Effects::EnableUnitFaithPurchase+0xbf9a8>
    0x24e0f00: add    rax,0x10
    0x24e0f04: mov    QWORD PTR [rbx],rax
    0x24e0f07: xorps  xmm0,xmm0
    0x24e0f0a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24e0f0e: mov    QWORD PTR [rbx+0x18],0x0
    0x24e0f16: pop    rbx
    0x24e0f17: ret
    */
    xp2::unimplemented(0x24e0ef0);
}

} // namespace xp2::GameEffects::Effects
