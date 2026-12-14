#include "xp2/GameEffects/Effects/AttachModifierEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235e380
void AttachModifierEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235e380: push   rbx
    0x235e381: mov    rbx,rdi
    0x235e384: lea    rsi,[rip+0xb3b3dd]        # 2e99768 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4038>
    0x235e38b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x235e390: lea    rsi,[rip+0xb3b3e1]        # 2e99778 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4048>
    0x235e397: mov    rdi,rbx
    0x235e39a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x235e39f: lea    rsi,[rip+0xb42f9c]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x235e3a6: mov    rdi,rbx
    0x235e3a9: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235e3ae: lea    rsi,[rip+0xc216a8]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x235e3b5: mov    rdi,rax
    0x235e3b8: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235e3bd: mov    rdi,rax
    0x235e3c0: pop    rbx
    0x235e3c1: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x235e380);
}

// XP2 pending 0x2433af0
// XP2 pending 0x2433b20
AttachModifierEffect::~AttachModifierEffect() {
    /* XP2 assembly
    0x2433af0: push   rbx
    0x2433af1: mov    rbx,rdi
    0x2433af4: mov    rax,QWORD PTR [rip+0x16d52f5]        # 3b08df0 <vtable for GameEffects::Effects::AttachModifierEffect+0xc35c8>
    0x2433afb: add    rax,0x10
    0x2433aff: mov    QWORD PTR [rbx],rax
    0x2433b02: lea    rdi,[rbx+0x28]
    0x2433b06: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x2433b0b: lea    rdi,[rbx+0x10]
    0x2433b0f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2433b14: mov    rdi,rbx
    0x2433b17: pop    rbx
    0x2433b18: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2433b20: push   rbx
    0x2433b21: mov    rbx,rdi
    0x2433b24: call   1edfc60 <GameEffects::Effects::AttachModifierEffect::~AttachModifierEffect()@plt>
    0x2433b29: mov    rdi,rbx
    0x2433b2c: pop    rbx
    0x2433b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433af0);
}

// XP2 pending 0x24d0d00
AttachModifierEffect::AttachModifierEffect() {
    /* XP2 assembly
    0x24d0d00: push   rbx
    0x24d0d01: mov    rbx,rdi
    0x24d0d04: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24d0d09: mov    rax,QWORD PTR [rip+0x16380e0]        # 3b08df0 <vtable for GameEffects::Effects::AttachModifierEffect+0xc35c8>
    0x24d0d10: add    rax,0x10
    0x24d0d14: mov    QWORD PTR [rbx],rax
    0x24d0d17: xorps  xmm0,xmm0
    0x24d0d1a: movups XMMWORD PTR [rbx+0x30],xmm0
    0x24d0d1e: movups XMMWORD PTR [rbx+0x20],xmm0
    0x24d0d22: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24d0d26: lea    rdi,[rbx+0x38]
    0x24d0d2a: pop    rbx
    0x24d0d2b: jmp    1fb81b0 <GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator()@plt>
    */
    xp2::unimplemented(0x24d0d00);
}

} // namespace xp2::GameEffects::Effects
