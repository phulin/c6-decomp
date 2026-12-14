#include "xp2/GameEffects/Effects/AdjustUnitTagEraProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235b940
const char * AdjustUnitTagEraProduction::GetTypeName() {
    /* XP2 assembly
    0x235b940: lea    rax,[rip+0xab7a76]        # 2e133bd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x190d>
    0x235b947: ret
    */
    xp2::unimplemented(0x235b940);
}

// XP2 pending 0x235b950
void AdjustUnitTagEraProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b950: ret
    */
    xp2::unimplemented(0x235b950);
}

// XP2 pending 0x2433770
// XP2 pending 0x24337a0
AdjustUnitTagEraProduction::~AdjustUnitTagEraProduction() {
    /* XP2 assembly
    0x2433770: push   rbx
    0x2433771: mov    rbx,rdi
    0x2433774: mov    rax,QWORD PTR [rip+0x16e063d]        # 3b13db8 <vtable for GameEffects::Effects::AdjustUnitTagEraProduction+0xcf170>
    0x243377b: add    rax,0x10
    0x243377f: mov    QWORD PTR [rbx],rax
    0x2433782: lea    rdi,[rbx+0x8]
    0x2433786: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243378b: mov    rdi,rbx
    0x243378e: pop    rbx
    0x243378f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24337a0: push   rbx
    0x24337a1: mov    rbx,rdi
    0x24337a4: call   1e83830 <GameEffects::Effects::AdjustUnitTagEraProduction::~AdjustUnitTagEraProduction()@plt>
    0x24337a9: mov    rdi,rbx
    0x24337ac: pop    rbx
    0x24337ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433770);
}

// XP2 pending 0x24ca5f0
AdjustUnitTagEraProduction::AdjustUnitTagEraProduction() {
    /* XP2 assembly
    0x24ca5f0: push   rbx
    0x24ca5f1: mov    rbx,rdi
    0x24ca5f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ca5f9: mov    rax,QWORD PTR [rip+0x16497b8]        # 3b13db8 <vtable for GameEffects::Effects::AdjustUnitTagEraProduction+0xcf170>
    0x24ca600: add    rax,0x10
    0x24ca604: mov    QWORD PTR [rbx],rax
    0x24ca607: xorps  xmm0,xmm0
    0x24ca60a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24ca60e: mov    QWORD PTR [rbx+0x18],0x0
    0x24ca616: pop    rbx
    0x24ca617: ret
    */
    xp2::unimplemented(0x24ca5f0);
}

} // namespace xp2::GameEffects::Effects
