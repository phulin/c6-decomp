#include "xp2/GameEffects/Effects/AdjustUnitDomainProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2356aa0
const char * AdjustUnitDomainProduction::GetTypeName() {
    /* XP2 assembly
    0x2356aa0: lea    rax,[rip+0xabb27d]        # 2e11d24 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x274>
    0x2356aa7: ret
    */
    xp2::unimplemented(0x2356aa0);
}

// XP2 pending 0x2356ab0
void AdjustUnitDomainProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2356ab0: ret
    */
    xp2::unimplemented(0x2356ab0);
}

// XP2 pending 0x2432db0
// XP2 pending 0x2432de0
AdjustUnitDomainProduction::~AdjustUnitDomainProduction() {
    /* XP2 assembly
    0x2432db0: push   rbx
    0x2432db1: mov    rbx,rdi
    0x2432db4: mov    rax,QWORD PTR [rip+0x16d6915]        # 3b096d0 <vtable for GameEffects::Effects::AdjustUnitDomainProduction+0xc71d8>
    0x2432dbb: add    rax,0x10
    0x2432dbf: mov    QWORD PTR [rbx],rax
    0x2432dc2: lea    rdi,[rbx+0x8]
    0x2432dc6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2432dcb: mov    rdi,rbx
    0x2432dce: pop    rbx
    0x2432dcf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2432de0: push   rbx
    0x2432de1: mov    rbx,rdi
    0x2432de4: call   1f8bb40 <GameEffects::Effects::AdjustUnitDomainProduction::~AdjustUnitDomainProduction()@plt>
    0x2432de9: mov    rdi,rbx
    0x2432dec: pop    rbx
    0x2432ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432db0);
}

// XP2 pending 0x24b51f0
AdjustUnitDomainProduction::AdjustUnitDomainProduction() {
    /* XP2 assembly
    0x24b51f0: push   rbx
    0x24b51f1: mov    rbx,rdi
    0x24b51f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24b51f9: mov    rax,QWORD PTR [rip+0x16544d0]        # 3b096d0 <vtable for GameEffects::Effects::AdjustUnitDomainProduction+0xc71d8>
    0x24b5200: add    rax,0x10
    0x24b5204: mov    QWORD PTR [rbx],rax
    0x24b5207: xorps  xmm0,xmm0
    0x24b520a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24b520e: mov    QWORD PTR [rbx+0x18],0x0
    0x24b5216: pop    rbx
    0x24b5217: ret
    */
    xp2::unimplemented(0x24b51f0);
}

} // namespace xp2::GameEffects::Effects
